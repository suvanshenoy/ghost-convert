#ifndef JSON_TO_TEXT_HPP
#define JSON_TO_TEXT_HPP

#include "../file_reader.hpp"
#include "../file_writer.hpp"
#include <filesystem>
#include <nlohmann/json.hpp>
#include <nlohmann/json_fwd.hpp>

using ghost_convert::utility::file_reader;
using ghost_convert::utility::file_writer;
using nlohmann::json;

namespace ghost_convert::data_converter {

struct json_to_text {

    static void convert(file_reader &file_reader,
                        file_writer &file_writer,
                        const std::filesystem::path &json_file_path,
                        const std::filesystem::path &text_file_path);
};

} // namespace ghost_convert::data_converter
#endif
