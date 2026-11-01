cmake_minimum_required(VERSION 3.20..4.3)
project(ghost-convert CXX)

include("${CMAKE_SOURCE_DIR}/cmake/options.cmake")

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/bin")

add_executable(${PROJECT_NAME}
  "${CMAKE_SOURCE_DIR}/lib/ghost_convert.cpp"
)

target_link_libraries(${PROJECT_NAME} PRIVATE
  ghost_convert
  lib
)


add_subdirectory(lib/ghost_convert)
add_subdirectory(lib)
add_subdirectory(test)

target_compile_options(${PROJECT_NAME}
  PRIVATE
   -Wall
   -Wextra
   -Wpedantic
   -Werror
)

target_link_options(${PROJECT_NAME}
   PRIVATE
    -fsanitize=address
    -fsanitize=leak
    -fsanitize=undefined
)

if(BUILD_NLOHMANN_JSON)
  message("building nlohmann_json")
  include("${CMAKE_SOURCE_DIR}/cmake/deps/nlohmann_json.cmake")
  target_link_libraries(${PROJECT_NAME} PRIVATE
    nlohmann_json::nlohmann_json
    lib
    ghost_convert
  )
endif()

if(BUILD_GTEST)
  add_executable(ghost-convert-test
    "${CMAKE_SOURCE_DIR}/test/main_test.cpp"
  )
  message("building gtest")
  include("${CMAKE_SOURCE_DIR}/cmake/deps/gtest.cmake")
  target_link_libraries(ghost-convert-test PRIVATE
    GTest::gtest
    GTest::gtest_main
    test
    lib
    ghost_convert
  )

  include(GoogleTest)
  gtest_discover_tests(ghost-convert-test)
endif()
