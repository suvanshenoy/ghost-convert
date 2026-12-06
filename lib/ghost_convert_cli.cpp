#include "ghost_convert_cli.hpp"
#include <print>
#include <string_view>

using ghost_convert::core::cli;

auto cli::list_files_by_extension(std::string_view arg1, std::string_view arg2) -> void {

  const auto &search_path =
      arg2.substr(arg2.find("--path=") + std::string_view("--path=").length());

  file_finder file_finder(search_path);

  const auto &file_extension =
      arg1.substr(arg1.find("--extension=") + std::string_view("--extension=").length());

  const auto &res = file_finder::search_by_extension(file_finder, file_extension);

  if (!res.has_value()) {
    file_finder::handle_error(res);
  } else {
    for (const auto &ele : res.value()) {
      std::println("{}", ele);
    }
  }
}

auto cli::list_files_by_name(std::string_view arg1,
                             std::string_view arg2,
                             std::string_view arg3) -> void {

  const auto &search_path =
      arg2.substr(arg2.find("--path=") + std::string_view("--path=").length());

  file_finder file_finder(search_path);

  const auto &file_name =
      arg1.substr(arg1.find("--name=") + std::string_view("--name=").length());

  const auto &case_sensitive = arg3.substr(
      arg3.find("--case-sensitive=") + std::string_view("--case-sensitive=").length());

  bool is_case_sensitive{};
  std::istringstream iss(static_cast<std::string>(case_sensitive));
  iss >> std::boolalpha >> is_case_sensitive;

  const auto &res =
      file_finder::search_by_name(file_finder, file_name, is_case_sensitive);

  if (!res.has_value()) {
    file_finder::handle_error(res);
  } else {
    for (const auto &ele : res.value()) {
      std::println("{}", ele);
    }
  }
}

auto cli::from_x_to_y(std::string_view from, std::string_view to) -> void {

  const auto &src_path =
      from.substr(from.find("--from=") + std::string_view("--from=").length());

  const auto &dest_path =
      to.substr(to.find("--to=") + std::string_view("--to=").length());

  file_reader file_reader;
  file_writer file_writer;
  pdf_to_text pdf_to_text;

  if (src_path.ends_with(".json") && dest_path.ends_with(".txt")) {
    json_to_text::convert(file_reader, file_writer, src_path, dest_path);
  } else if (src_path.ends_with(".pdf") && dest_path.ends_with(".txt")) {
    pdf_to_text::convert(pdf_to_text, src_path, dest_path);
  }
}

auto cli::print_usage() -> void {
  std::println("Usage: ghost-convert [options] <command>");
  std::println();
  std::println("Options:");
  std::println("  {}", "--name");
  std::println("  {}", "--path");
  std::println("  {}", "--case-sensitive");
  std::println("  {}={} {}={}", "--from", "[file_path]", "--to", "[file_path]");
}
