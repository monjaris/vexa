--- SETUP
local VX_VERSION = "0.5.0"

set_project("vexa")
set_version(VX_VERSION)


option("lib")
    set_values("shared", "static")
    set_default("shared")
    set_description("whether vexa should be compiled as shared or static library")
option_end()

option("system")
    set_default(false)
    set_description("whether vexa should depend on system's shared sdl3 & sdl3-ttf")
option_end()


if is_mode("debug") then
    add_cxxflags(
        "-Wall", "-Wextra",
        "-Wuninitialized", "-Werror=uninitialized", "-Werror=return-type",
        "-Wno-unused-parameter",
        "-Wno-unused-function",
        "-Wno-unused-variable",
        "-Wno-unused-const-variable"
    )
end


--- DEPS
add_requires("libsdl3", {system = get_config("system")})
add_requires("libsdl3_ttf", {system = get_config("system")})

add_repositories("mj-xrepo https://github.com/monjaris/mj-xrepo")
add_requires("tiny-fmt", {system = false})
add_requires("preluder", {system = false})


--- CONFIG
add_rules("mode.debug", "mode.release");
set_defaultmode("debug")
add_rules("plugin.compile_commands.autoupdate")

set_languages("c++23")
add_includedirs("include/", {public = true})
add_cxxflags(
    "-fno-exceptions", "-fno-rtti"
)


-- copy targets' output file to the project root with a .(mode) suffix
after_build(function(target)
    local out = target:filename() .. "." .. get_config("mode")
    os.cp(target:targetfile(), "$(projectdir)/" .. out)
end)


--- TARGETS
target("vexa")
    set_kind(get_config("lib"))
    set_languages("c++23")
    add_defines('VX_VERSION="'..VX_VERSION..'"', {public = true})

    add_files("src/*.cpp")
    add_files("src/renderer_backend/sdl/gfx.cpp")
    add_headerfiles("include/(vexa/**.hpp)")

    add_packages("libsdl3")
    add_packages("libsdl3_ttf")
    add_packages("tiny-fmt", {public = true})
    add_packages("preluder", {public = true})
    add_shflags("-Wl,--no-undefined")

    after_build(function(target)
        os.cp(target:targetfile(), "$(projectdir)/")
    end)


--- TESTS
target("game")  add_files("tests/game.cpp")  add_deps("vexa")
target("main")  add_files("tests/main.cpp")  add_deps("vexa")
target("bench")  add_files("tests/bench.cpp")  add_deps("vexa")
target("sdl")  add_files("tests/sdl3.cpp")  add_deps("vexa")  add_packages("libsdl3")
target("font")  add_files("tests/font.cpp")  add_deps("vexa")
target("time")  add_files("tests/time.cpp")  add_deps("vexa")
target("image")  add_files("tests/image.cpp")  add_deps("vexa")


--- EXAMPLES
includes("examples.lua")

---@diagnostic disable-next-line
for _, name in ipairs(examples) do
    target(name)
    set_kind("binary")
    add_files("examples/".. name .. "/" .. name ..".cpp")
    add_deps("vexa")
    target_end()
end
