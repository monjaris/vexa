# TODOs

- Angle::{clamp, normalize} are currently broken, FIX THEM

- there is no way to utilize Window::Trait

- replace if-null checks with IS_NULL() private macro

- add rest rendering methods to Renderer

- use TTF_TextEngine instead of sdl side font/text allocation

- add default font to the framework

- add fmt() methods for Rect, Vec2, Vec2i, Vec2u, Triangle, Circle etc.

- add Renderer::drawTexture() overload to be able to draw textures with specific rotation

- remove <cmath> dependency and implement low level math utilities in vexa::math

- implement vexa::input


- *TESTS* add/rewrite test files for these classes, with consistent testing framework:
    : Window, Image, Texture, Font


- *OPTIONALLY* add these type traits in types.hpp:
    is_const, is_volatile, is_pointer, is_array, is_enum, is_integral, is_floating_point, is_function


- try eliminating these headers from public API:
    <optional>  -- Event.hpp
    <algorithm>  -- Event.cpp
    <string>  -- Path.hpp, log.hpp
    <cstring>  -- StrBuf.hpp
