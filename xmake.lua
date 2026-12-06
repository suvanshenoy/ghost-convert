add_rules("mode.debug", "mode.release")
set_project("ghost-convert")
add_requires("gtest", "nlohmann_json 3.12.0", "poppler 21.03.0", "glib 2.89.2")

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
  add_packages("nlohmann_json", "poppler", "glib")
  add_sysincludedirs("/usr/include/poppler/cpp")
  add_syslinks("poppler-cpp")
  set_targetdir("bin")


target("ghost-convert-test")
  set_kind("binary")
  add_deps("test","ghost_convert")
  add_files("test/main_test.cpp")
  add_packages("gtest", "nlohmann_json", "poppler", "glib")
  add_sysincludedirs("/usr/include/poppler/cpp")
  add_syslinks("poppler-cpp")
  add_tests("default")
  set_targetdir("bin")
