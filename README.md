# vexa

Modern C++23 graphics and multimedia framework on top of SDL3.

Windowing, rendering, timing, image and font subsystems, fast RNG and more.

## Requirements

- C++23 compiler (clang/gcc)
- [xmake](https://xmake.io) build system


\- that's all!

## Build

Clone the repo.
```sh
git clone https://github.com/monjaris/vexa.git --depth=1 && cd ./vexa
```

With --lib flag you can choose vexa to build as **shared** or **static** library.
With --system flag you can choose whether dependencies are **downloaded** from repos or existing ones in the **system** are used.
```sh
xmake config  --lib=shared --system=false  # default
```

Use build script
```sh
./build.sh dev          # debug
./build.sh              # release

./example-runner.sh snake  # run a fun example :)
```

SDL3 and its satellite libraries are built and statically linked into vexa.
You don't need the SDL3 system package.

Minimal example

```c++
#include <vexa/vexa.hpp>

using namespace vexa;

int main()
{
    // Initialize Vexa
    initVX(Subsys::VIDEO);

    // create a window with 1280x720 size and default renderer
    auto window = Window{}
        .setSize({1280, 720})
        .setRenderer({})
        .create();

    auto& gfx = window.renderer();

    bool running = true;
    while (running)
    {
        while (auto event = Event::Poll()) {
            switch (event->type()) {
                case Event::QUIT: { running = false; break; }
                default: {}
            }
        }

        gfx.start(Color::BLACK);

        gfx.rectFill(Rect{480, 200, 320, 320}, Color::CYAN);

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

note: If you want to publish, fork the repo and do the same steps then make a PR, i will accept it!


# Layout
- `include/vexa/`       public headers
- `src/`                       sources files


# License (MIT)

See [License](LICENSE.txt).
