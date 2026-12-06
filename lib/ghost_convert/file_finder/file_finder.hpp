#ifndef FILE_FINDER_HPP
#define FILE_FINDER_HPP

#include "../error.hpp"
#include <algorithm>
#include <cstdint>
#include <expected>
#include <filesystem>
#include <print>
#include <ranges>
#include <sstream>
#include <string>
#include <string_view>
#include <utility>
#include <variant>
#include <vector>

using ghost_convert::error::path_error;

namespace ghost_convert::utility {

struct file_finder {
  private:
    std::vector<std::string> files;
    enum struct file_finder_error : std::uint8_t { file_extension, file_name };
    std::string_view search_path;

  public:
    explicit file_finder(std::string_view search_path) : search_path(search_path) {}

    static auto search_by_extension(file_finder &file_finder,
                                    std::string_view file_extension)
        -> std::expected<std::vector<std::string>,
                         std::variant<std::pair<path_error, std::string>,
                                      std::pair<file_finder_error, std::string>>> {
      std::filesystem::directory_entry path_direntry(file_finder.search_path);

      if (!path_direntry.exists()) {
        return std::unexpected(
            std::make_pair(path_error::not_found, path_direntry.path().string()));
      }

      if (!path_direntry.is_directory()) {
        return std::unexpected(
            std::make_pair(path_error::not_directory, path_direntry.path().string()));
      }

      for (const auto &path :
           std::filesystem::recursive_directory_iterator(file_finder.search_path)) {
        const auto &file_path = path.path().string();
        if (file_path.substr(file_path.find_last_of('.') + 1) == file_extension) {
          file_finder.files.emplace_back(file_path);
        }
      }

      if (file_finder.files.empty()) {
        return std::unexpected(std::make_pair(
            file_finder::file_finder_error::file_extension, file_extension.data()));
      }

      return file_finder.files;
    }

    static auto search_by_name(file_finder &file_finder,
                               std::string_view file_name,
                               bool is_case_sensitive = false)
        -> std::expected<std::vector<std::string>,
                         std::variant<std::pair<path_error, std::string>,
                                      std::pair<file_finder_error, std::string>>> {

      std::filesystem::directory_entry path_direntry(file_finder.search_path);

      if (!path_direntry.exists()) {
        return std::unexpected(
            std::make_pair(path_error::not_found, path_direntry.path().string()));
      }

      if (!path_direntry.is_directory()) {
        return std::unexpected(
            std::make_pair(path_error::not_directory, path_direntry.path().string()));
      }

      for (const auto &path :
           std::filesystem::recursive_directory_iterator(file_finder.search_path)) {
        auto file_path = path.path().string();

        std::stringstream ss;
        ss << file_path;
        const auto &untransformed_file_path = ss.str();

        if (is_case_sensitive) {
          std::ranges::transform(
              file_path.cbegin(),
              file_path.cend(),
              file_path.begin(),
              [](unsigned char arg) -> int { return std::tolower(arg); });
        }

        for (const auto &path : file_path | std::views::split('/')) {
          if (std::ranges::to<std::string>(path).contains(file_name)) {
            file_finder.files.emplace_back(untransformed_file_path);
          }
        }
      }

      if (file_finder.files.empty()) {
        return std::unexpected(
            std::make_pair(file_finder::file_finder_error::file_name, file_name.data()));
      }

      return file_finder.files;
    }

    static auto handle_error(
        const std::expected<std::vector<std::string>,
                            std::variant<std::pair<path_error, std::string>,
                                         std::pair<file_finder_error, std::string>>>
            &value) -> void {
      if (std::holds_alternative<std::pair<file_finder::file_finder_error, std::string>>(
              value.error())) {
        const auto &file_finder_error_pair =
            std::get<std::pair<file_finder::file_finder_error, std::string>>(
                value.error());

        switch (file_finder_error_pair.first) {
          case file_finder::file_finder_error::file_extension:
            std::println("[error] file with extension {} not found",
                         file_finder_error_pair.second);
            break;

          case file_finder::file_finder_error::file_name:
            std::println("[error] file with name {} not found",
                         file_finder_error_pair.second);
            break;
        }
      } else {
        const auto &path_error_pair =
            std::get<std::pair<path_error, std::string>>(value.error());

        switch (path_error_pair.first) {
          case path_error::not_found:
            std::println("[error] path {} not found", path_error_pair.second);
            break;

          case path_error::not_directory:
            std::println("[error] path {} is not a directory", path_error_pair.second);
            break;
        }
      }
    }
};
} // namespace ghost_convert::utility

#endif
