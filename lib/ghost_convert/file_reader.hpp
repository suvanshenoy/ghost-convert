#ifndef FILE_READER_HPP
#define FILE_READER_HPP

#include <filesystem>
#include <fstream>
#include <string>

namespace GhostConvert::Utility {
struct FileReader {
  private:
    std::ifstream file;

  public:
    static auto read(FileReader &file_reader, const std::filesystem::path &path)
        -> std::string {
      file_reader.file.open(path);
      std::stringstream stream;
      stream << file_reader.file.rdbuf();
      return stream.str();
    }

    ~FileReader() { this->file.close(); }
};
} // namespace GhostConvert::Utility
#endif
