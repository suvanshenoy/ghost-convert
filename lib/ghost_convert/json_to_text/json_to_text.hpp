#ifndef JSON_TO_TEXT_HPP
#define JSON_TO_TEXT_HPP

#include "../file_reader.hpp"
#include "../file_writer.hpp"
#include <filesystem>
#include <nlohmann/json.hpp>
#include <nlohmann/json_fwd.hpp>

using GhostConvert::Utility::FileReader;
using GhostConvert::Utility::FileWriter;
using nlohmann::json;

namespace GhostConvert::DataConverter {

struct JsonToText {
    static void convert(FileReader &file_reader,
                        FileWriter &file_writer,
                        const std::filesystem::path &json_file_path,
                        const std::filesystem::path &text_file_path) {
      auto result = FileReader::read(file_reader, json_file_path);
      json data = json::parse(result);
      FileWriter::write(file_writer, data, text_file_path);
    }
};

} // namespace GhostConvert::DataConverter
#endif
