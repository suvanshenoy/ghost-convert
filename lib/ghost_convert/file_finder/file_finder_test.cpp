#include "file_finder.hpp"
#include <filesystem>
#include <format>
#include <fstream>
#include <gtest/gtest.h>
#include <string>
#include <vector>

using ghost_convert::utility::file_finder;

namespace {
auto mock_file_finder(std::vector<std::string> mock_files)
    -> std::pair<std::string, std::vector<std::string>> {
  const auto &root_current_path = std::filesystem::current_path().string();
  std::filesystem::current_path(
      std::format("{}/lib/ghost_convert/file_finder", root_current_path));

  std::filesystem::create_directory("mock_files");
  const auto &prev_current_path = std::filesystem::current_path().string();

  std::filesystem::current_path(std::format("{}/mock_files", prev_current_path));
  const auto &current_path = std::filesystem::current_path().string();

  for (std::size_t i = 0; i < 2; i++) {
    mock_files.push_back(std::format("{}/{}{}.pdf", current_path, "foo", i + 1));
  }

  std::ofstream outfile;
  for (const auto &mock_file : mock_files) {
    outfile.open(mock_file);
    outfile.close();
  }

  std::filesystem::current_path(root_current_path);
  return {current_path, mock_files};
}
} // namespace

TEST(file_finder, search_by_extension) {
  auto res = mock_file_finder(std::vector<std::string>{});
  file_finder file_finder(res.first);
  const auto &search_by_extension = file_finder::search_by_extension(file_finder, "pdf");

  if (!search_by_extension.has_value()) {
    file_finder::handle_error(search_by_extension);
  } else {
    ASSERT_EQ(search_by_extension.value(), std::vector<std::string>{res.second});
  }
}

TEST(file_finder, search_by_name) {
  auto res = mock_file_finder(std::vector<std::string>{});
  file_finder file_finder(res.first);
  const auto &search_by_name = file_finder::search_by_name(file_finder, "foo1", true);

  if (!search_by_name.has_value()) {
    file_finder::handle_error(search_by_name);
  } else {
    res.second.pop_back();
    ASSERT_EQ(search_by_name.value(), std::vector<std::string>{res.second});
  }
}
