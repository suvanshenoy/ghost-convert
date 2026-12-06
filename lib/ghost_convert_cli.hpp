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
        -> void;

    static auto list_files_by_name(std::string_view arg1,
                                   std::string_view arg2,
                                   std::string_view arg3) -> void;

    static auto from_x_to_y(std::string_view from, std::string_view to) -> void;

    static auto print_usage() -> void;
};
} // namespace ghost_convert::core

#endif
