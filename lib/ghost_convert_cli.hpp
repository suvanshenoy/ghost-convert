#ifndef CLI_HPP
#define CLI_HPP

#include "ghost_convert/file_finder/file_finder.hpp"
#include "ghost_convert/file_reader.hpp"
#include "ghost_convert/file_writer.hpp"
#include "ghost_convert/json_to_text/json_to_text.hpp"
#include "ghost_convert/pdf_to_text/pdf_to_text.hpp"
#include <print>
#include <sstream>
#include <string_view>

using ghost_convert::data_converter::json_to_text;
using ghost_convert::document_converter::pdf_to_text;
using ghost_convert::utility::file_finder;
using ghost_convert::utility::file_reader;
using ghost_convert::utility::file_writer;

namespace ghost_convert::core {

struct cli {
    static auto list_files_by_extension(std::string_view arg1, std::string_view arg2)
        -> void {

      const auto &search_path =
          arg2.substr(arg2.find("--path=") + std::string_view("--path=").length());

      file_finder file_finder(search_path);

      const auto &file_extension = arg1.substr(arg1.find("--extension=") +
                                               std::string_view("--extension=").length());

      const auto &res = file_finder::search_by_extension(file_finder, file_extension);

      if (!res.has_value()) {
        file_finder::handle_error(res);
      } else {
        for (const auto &ele : res.value()) {
          std::println("{}", ele);
        }
      }
    }
    static auto list_files_by_name(std::string_view arg1,
                                   std::string_view arg2,
                                   std::string_view arg3) -> void {

      const auto &search_path =
          arg2.substr(arg2.find("--path=") + std::string_view("--path=").length());

      file_finder file_finder(search_path);

      const auto &file_name =
          arg1.substr(arg1.find("--name=") + std::string_view("--name=").length());

      const auto &case_sensitive =
          arg3.substr(arg3.find("--case-sensitive=") +
                      std::string_view("--case-sensitive=").length());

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

    static auto from_x_to_y(std::string_view from, std::string_view to) {

      const auto &src_path =
          from.substr(from.find("--from=") + std::string_view("--from=").length());

      const auto &dest_path =
          to.substr(to.find("--to=") + std::string_view("--to=").length());

      file_reader file_reader;
      file_writer file_writer;

      json_to_text::convert(file_reader, file_writer, src_path, dest_path);
    }

    static auto extract_from_pdf() {
      pdf_to_text pdf_to_text;
      pdf_to_text::extract(pdf_to_text);
    }

    static auto print_usage() -> void {
      std::println("Usage: ghost-convert [options] <command>");
      std::println();
      std::println("Options:");
      std::println("  {}", "--name");
      std::println("  {}", "--path");
      std::println("  {}", "--case-sensitive");
      std::println("  {}={} {}={}", "--from", "[file_path]", "--to", "[file_path]");
    }
};
} // namespace ghost_convert::core

#endif
