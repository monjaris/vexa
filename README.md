# vexa

Modern C++23 graphics and multimedia framework on top of SDL3.


## Features:

- Window management
- 2D rendering
- Image and texture management
- Font rendering
- Event handling and input
- Timing utilities
- Fast pseudo-RNG


## Requirements

- C++23 compiler (clang/gcc)
- [*xmake*](https://xmake.io) build system


\- that's all!

## Build

Clone the repo.
```bash
git clone https://github.com/monjaris/vexa.git --depth=1 && cd ./vexa
```

|   Option   |      Description      |               Values               |
|------------|-----------------------|------------------------------------|
| \--lib     | choose library kind   | **shared**(*default*), **static**  |
| \--system  | system libraries      | **true**, **false**(*default*)     |


```bash
# --system being enabled will make build faster but dependents must exists on system.
xmake config  --lib=shared --system=true  # default behaviour
```

Use the build script to hand control to xmake
```bash
./build.sh dev          # debug
./build.sh              # release

./example-runner.sh snake  # run a fun example :)
```

SDL3 and its satellite libraries are built and statically linked into vexa.
You don't need the SDL3 system package.



# Basic example

```cpp
#include <vexa/vexa.hpp>

using namespace vexa;

int main()
{
    // Initialize vexa with VIDEO subsystem (resources get released by the internal guard)
    initVX(Subsys::VIDEO);

    // create a resizable window with 1280x720 size and default renderer
    auto window = Window{}
        .setSize({1280, 720})
        .setRenderer({})
        .setResizable()
        .create();

    auto& gfx = window.renderer();

    bool running = true;
    while (running)
    {
        while (auto event = Event::Poll()) {
            switch (event->type()) {
                // handle window manager close request
                case Event::QUIT: { running = false; break; }

                // handle key down event and stop running when escape is pressed
                case Event::KEY_DOWN: {
                    if (event->kb().key == Key::ESC) running = false;
                    break;
                }

                default: {}
            }
        }

        gfx.start(Color::BLACK);

        // draw a filled rectangle
        gfx.rectFill(Rect{480, 200, 320, 320}, Color::CYAN);

        // present renderer content and sleep for 16ms
        gfx.finish();
        time::sleep(time::Millis(16.67));
    }

}
```

This draws a cyan rectangle on a black screen.


# Creating examples for vexa
1. clone this repo
2. find `examples.lua` file
3. add your own example name to the `examples` list
4. go to `examples/` directory and copy and paste `_example_template_.cpp`
5. rename it to `<name-added-to-list>.cpp`
6. fill the example header and implement your example

note: If you want your example publish,
fork the repo and do the same steps and make a PR, i will accept it!


# Layout
- `include/vexa/`       **public headers**
- `src/`                **sources files**
- `tests/`              **project tests**
- `examples/`           **examples contributors made**


# License (MIT)

*See* [License](LICENSE.txt).
