#include "vexa/vexa.hpp"
#include <string>
#include <filesystem>

using namespace vexa;



int main()
{
    vexa::initVX(Subsys::VIDEO | Subsys::FONT);

    Window::Cfg window_cfg;
    window_cfg.size = {1280, 720};
    window_cfg.is_resizable = true;

    Window window = Window(window_cfg).setRenderer({}).create();
    Renderer& gfx = window.renderer();
    gfx.setMode(Renderer::STRETCH);

    Image image = Image::Load("tests/assets/gd.png");
    image.resize(image.size().scale(0.6));
    image.rotate(Angle::Deg(60));
    Texture texture = gfx.createTexture(std::move(image));

    // loads vexa's default embedded font (ttf-opensans)
    Font vx_font = Font::Load(nullptr, 48);


    bool running = true;
    while(running)
    {
        while (auto event = Event::Poll()) {
            switch (event->type()) {
                case Event::QUIT: { running = false; break; }

                case Event::KEY_DOWN: {
                    if (event->kb().key == Key::ESC) { running = false; }

                    break;
                }

                default : break;
            }
        }

        gfx.start(Color::BLACK);

        // draw geometry dash texture
        gfx.drawTexture(texture, {140, 150});

        // draw a filled triangle, rectangle and circle
        gfx.triangleFill(Triangle{{761, 80}, {686, 230}, {836, 230}}, Color::RED);
        gfx.rectFill(Rect{{868, 80}, {150, 150}}, Color::BLUE);
        gfx.circleFill(Circle{{1125, 155}, 75}, Color::YELLOW, Circle::CRISP);

        {
            const char* text = "Hello, Vexa!";

            Vec2 text_pos = {
                (window_cfg.size->toVec2().scale(0.5) - vx_font.measure(text).toVec2().scale(0.5))
                .scaleY(1.5)
            };

            gfx.drawText(
                vx_font, text, move(text_pos), Color::WHITE
            );
        }

        gfx.finish();
        time::sleep(time::Millis{16.6});
    }

}
