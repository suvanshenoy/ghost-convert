#ifndef FILE_WRITER_HPP
#define FILE_WRITER_HPP

#include <filesystem>
#include <fstream>
#include <nlohmann/json.hpp>
#include <ostream>
#include <sstream>

using nlohmann::json;

namespace ghost_convert::utility {

struct file_writer {
  private:
    std::ofstream file;

  public:
    static auto write(file_writer &file_writer,
                      json data,
                      const std::filesystem::path &path) -> void {
      file_writer.file.open(path);

      if (file_writer.file.is_open()) {
        for (const auto &[key, value] : data.items()) {
          std::ostringstream stream;
          stream << key << "=" << value;
          file_writer.file << stream.str() << '\n';
        }
      }
    }

    ~file_writer() { this->file.close(); }
};

} // namespace ghost_convert::utility
#endif
