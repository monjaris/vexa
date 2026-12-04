#include "vexa/vexa.hpp"
#include <string>
#include <filesystem>

using namespace vexa;



namespace {


int g_failed = 0;


void check(bool condition, const char* what) {
    if (condition) {
        log::info("PASS: {}", what);
    }
    else {
        ++g_failed;
        log::error("FAILED: {}", what);
    }
}


std::filesystem::path findProjectRoot()
{
    std::filesystem::path current = os::execPath().cstr();

    while (!current.empty()) {
        if (std::filesystem::exists(current / ".clangd")) {
            return current;
        }

        const std::filesystem::path parent = current.parent_path();

        if (parent == current) {
            break;
        }

        current = parent;
    }

    return {};
}


} // namespace



int main()
{
    initVX(Subsys::VIDEO);

    auto window = Window{}
        .setSize({1280, 720})
        .setRenderer(Renderer::Cfg{})
        .create();
    auto& gfx = window.renderer();
    gfx.setMode(Renderer::STRETCH);

    std::filesystem::path root = findProjectRoot();
    if (root.empty()) root = std::filesystem::current_path();

    const std::string asset_path = (root / "tests" / "assets" / "gd.png").string();

    Image image = Image::Load(asset_path.c_str());
    check(image.data() != nullptr, "Image::Load returns a valid surface for an existing path");
    check(isCstrEqu(image.path(), asset_path.c_str()), "Image::Load stores the source path");
    check(image.size() == Vec2i{360, 357}, "Image::size returns the source image dimensions");
    check(image.pitch() > 0, "Image::pitch returns a valid pitch");

    Image clone = image.clone();
    check(clone.data() != nullptr, "Image::clone returns a valid surface");
    check(clone.size() == image.size(), "Image::clone preserves the image size");
    check(isCstrEqu(clone.path(), image.path()), "Image::clone preserves the image path");
    check(clone.data() != image.data(), "Image::clone produces a distinct image");

    Image source = Image::Load(asset_path.c_str());
    Image copy = source.clone();
    source.resize(Vec2i{180, 179}, Image::Resize::LINEAR);
    check(copy.size() == Vec2i{360, 357}, "a cloned image is independent from its source");
    check(source.size() == Vec2i{180, 179}, "resizing an image only resizes that image");

    image.rotate(Angle::Deg(90));
    check(image.data() != nullptr, "Image::rotate keeps the image loaded");
    check(image.size() == Vec2i{357, 360}, "Image::rotate rotates the image");

    image.mirror();
    check(image.data() != nullptr, "Image::mirror keeps the image loaded");

    image.flip();
    check(image.data() != nullptr, "Image::flip keeps the image loaded");

    {
        Image transient = Image::Load(asset_path.c_str());
        check(transient.data() != nullptr, "Image::Load works inside a local scope");
        RefMut<Image> transient_ref{transient};
        Image::Unload(transient_ref);
        check(transient.data() == nullptr, "Image::Unload releases the surface");
    }

    Texture texture = gfx.createTexture(std::move(image));
    if (!texture.exists()) {
        tfmt::println("The texture is loaded from relative path, inspect the source code");
        ::exit(1);
    }

    bool running = true;
    while (running)
    {
        while (auto event = Event::Poll()) {
            switch (event->type())
            {
                case Event::QUIT: { running = false; break; }

                case Event::KEY_DOWN: {
                    if (event->kb().key == Key::ESC) { running = false; }
                    break;
                }

                default: { break; }
            }
        }

        gfx.start(Color::BLACK);
        gfx.drawTexture(texture, {100, 100}, Color::RED);
        gfx.finish();
        time::sleep(time::Millis{16.67});
    }

    if (g_failed > 0) {
        tfmt::println("IMAGE TESTS FAILED: {} checks failed", g_failed);
        ::exit(1);
    }

    tfmt::println("all image checks passed");
    return 0;
}
