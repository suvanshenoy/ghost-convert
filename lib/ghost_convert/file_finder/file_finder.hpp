#ifndef FILE_FINDER_HPP
#define FILE_FINDER_HPP

#include "../error.hpp"
#include <cstdint>
#include <expected>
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
                                      std::pair<file_finder_error, std::string>>>;

    static auto search_by_name(file_finder &file_finder,
                               std::string_view file_name,
                               bool is_case_sensitive = false)
        -> std::expected<std::vector<std::string>,
                         std::variant<std::pair<path_error, std::string>,
                                      std::pair<file_finder_error, std::string>>>;

    static auto handle_error(
        const std::expected<std::vector<std::string>,
                            std::variant<std::pair<path_error, std::string>,
                                         std::pair<file_finder_error, std::string>>>
            &value) -> void;
};
} // namespace ghost_convert::utility

#endif
