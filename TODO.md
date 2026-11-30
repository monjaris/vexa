# TODOs

- add -Wsequence-point warning ignore pragma to the event module's relevant place

- fix client warning caused by xmake's version attachment

- add resize and rotation methods in Image

- add Renderer::drawTexture() overload to be able to draw textures with specific rotation

- add fmt() methods for Rect, Vec2, Vec2i, Vec2u, Triangle, Circle etc.

- optimize Renderer::drawText() by using TTF_TextEngine instead of SDL_Texture

- try eliminating these headers from public API:
    <optional>  -- Event.hpp
    <algorithm>  -- Event.cpp
    <string>  -- Path.hpp, log.hpp
    <cstring>  -- StrBuf.hpp
    <cmath>  -- math.hpp

- implement namespace vexa::input

- add default font to the framework

- add line rendering methods to Renderer
