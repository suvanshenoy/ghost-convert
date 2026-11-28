add_rules("mode.debug", "mode.release")
set_project("ghost-convert")
add_requires("gtest")
add_requires("nlohmann_json 3.12.0")

set_policy("build.sanitizer.address", true)
set_policy("build.sanitizer.undefined", true)
set_policy("build.sanitizer.leak", true)

set_languages("c++26")
set_warnings("all")

set_optimize("faster")

includes("lib/xmake.lua")
includes("lib/ghost_convert/xmake.lua")
includes("test/xmake.lua")

target("ghost-convert")
  set_kind("binary")
  add_deps("ghost_convert","lib")
  add_files("lib/*.cpp")
  add_packages("nlohmann_json")
  set_targetdir("bin")


target("ghost-convert-test")
  set_kind("binary")
  add_deps("test","ghost_convert")
  add_files("test/main_test.cpp")
  add_packages("gtest")
  add_packages("nlohmann_json")
  add_tests("default")
  set_targetdir("bin")
