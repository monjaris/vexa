# TODOs

- Angle::{clamp, normalize} are currently broken, FIX THEM

- add resize and rotation methods in Image

- replace if-null checks with IS_NULL() private macro

- add rest rendering methods to Renderer

- use TTF_TextEngine instead of sdl side font/text allocation

- add default font to the framework

- add fmt() methods for Rect, Vec2, Vec2i, Vec2u, Triangle, Circle etc.

- add Renderer::drawTexture() overload to be able to draw textures with specific rotation

- remove <cmath> dependency and implement low level math utilities in vexa::math

- implement namespace vexa::input

- try eliminating these headers from public API:
    <optional>  -- Event.hpp
    <algorithm>  -- Event.cpp
    <string>  -- Path.hpp, log.hpp
    <cstring>  -- StrBuf.hpp
