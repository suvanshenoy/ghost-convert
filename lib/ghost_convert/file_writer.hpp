#ifndef FILE_WRITER_HPP
#define FILE_WRITER_HPP

#include <filesystem>
#include <fstream>
#include <nlohmann/json.hpp>
#include <ostream>
#include <sstream>

using nlohmann::json;

namespace GhostConvert::Utility {
struct FileWriter {
  private:
    std::ofstream file;

  public:
    static auto
    write(FileWriter &file_writer, json data, const std::filesystem::path &path) -> void {
      file_writer.file.open(path);

      if (file_writer.file.is_open()) {
        for (const auto &[key, value] : data.items()) {
          std::ostringstream stream;
          stream << key << "=" << value;
          file_writer.file << stream.str() << '\n';
        }
      }
    }

    ~FileWriter() { this->file.close(); }
};
} // namespace GhostConvert::Utility
#endif
