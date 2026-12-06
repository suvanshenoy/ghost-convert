#ifndef PDF_TO_TEXT_HPP
#define PDF_TO_TEXT_HPP

#include "poppler/cpp/poppler-document.h"
#include <filesystem>
#include <memory>

namespace ghost_convert::document_converter {

struct pdf_to_text {
  private:
    std::unique_ptr<poppler::document> doc;

    static auto load_from_file(const std::filesystem::path &file_path)
        -> std::unique_ptr<poppler::document>;

  public:
    static auto convert(pdf_to_text &pdf_to_text,
                        const std::filesystem::path &pdf_file_path,
                        const std::filesystem::path &text_file_path) -> void;
};
} // namespace ghost_convert::document_converter
#endif
