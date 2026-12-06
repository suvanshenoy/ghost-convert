#include "ghost_convert_cli.hpp"
#include <algorithm>
#include <span>
#include <string_view>
#include <vector>

using ghost_convert::core::cli;

auto main(int argc, char **argv) -> int {
  const auto &args = std::span(argv, std::size_t(argc));
  std::vector<std::string_view> v_args;

  for (const auto &arg : args) {
    if (static_cast<std::string_view>(arg).contains("--extension") ||
        static_cast<std::string_view>(arg).contains("--path")) {
      v_args.emplace_back(arg);
    }
    if (static_cast<std::string_view>(arg).contains("--name") ||
        static_cast<std::string_view>(arg).contains("--path") ||
        static_cast<std::string_view>(arg).contains("--case-sensitive")) {
      v_args.emplace_back(arg);
    }
    if (static_cast<std::string_view>(arg).contains("--from") ||
        static_cast<std::string_view>(arg).contains("--to")) {
      v_args.emplace_back(arg);
    }
    if (static_cast<std::string_view>(arg).contains("--pdf-to-text")) {
      v_args.emplace_back(arg);
    }
  }

  auto check_if_arg_exist = [v_args](std::string_view arg) -> bool {
    return std::ranges::any_of(v_args, [arg](std::string_view foo) -> bool {
      return foo.substr(0, foo.find('=')) == arg;
    });
  };

  if (check_if_arg_exist("--extension")) {
    cli::list_files_by_extension(v_args.at(0), v_args.at(1));
  } else if (check_if_arg_exist("--name")) {
    cli::list_files_by_name(v_args.at(0), v_args.at(1), v_args.at(3));
  } else if (check_if_arg_exist("--from")) {
    cli::from_x_to_y(v_args.at(0), v_args.at(1));
  } else if (check_if_arg_exist("--pdf-to-text")) {
    cli::extract_from_pdf();
  } else {
    cli::print_usage();
  }
}
