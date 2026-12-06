#ifndef FILE_READER_HPP
#define FILE_READER_HPP

#include <filesystem>
#include <fstream>
#include <string>

namespace ghost_convert::utility {

struct file_reader {
  private:
    std::ifstream file;

  public:
    static auto read(file_reader &file_reader, const std::filesystem::path &path)
        -> std::string {
      file_reader.file.open(path);
      std::stringstream stream;
      stream << file_reader.file.rdbuf();
      return stream.str();
    }

    ~file_reader() { this->file.close(); }
};

} // namespace ghost_convert::utility
#endif
