cmake_minimum_required(VERSION 3.20..4.3)
include(FetchContent)
message("Fetching nlohmann_json source from git")
FetchContent_Declare(
  json
  GIT_REPOSITORY https://github.com/nlohmann/json.git
  GIT_TAG v3.12.0
)
FetchContent_MakeAvailable(json)
