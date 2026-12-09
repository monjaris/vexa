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
        if (std::filesystem::exists(current / "xmake.lua")) {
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

    // test operations on image
    Image image = Image::Load(asset_path.c_str());
    Image clone = image.clone();
    Image source = Image::Load(asset_path.c_str());
    Image copy = source.clone();
    source.resize(Vec2i{180, 179}, Image::Resize::LINEAR);
    image.rotate(Angle::Deg(90));
    image.mirror();
    image.flip();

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
