#ifndef PDF_TO_TEXT_HPP
#define PDF_TO_TEXT_HPP

#include "poppler/cpp/poppler-document.h"
#include <filesystem>
#include <memory>
#include <print>

namespace ghost_convert::document_converter {

struct pdf_to_text {
  private:
    std::unique_ptr<poppler::document> doc;

    auto load_from_file(const std::filesystem::path &file_path)
        -> std::unique_ptr<poppler::document>;

  public:
    static auto extract(pdf_to_text &pdf_to_text) -> void {
      pdf_to_text.doc = pdf_to_text.load_from_file(
          "/home/hp/Downloads/diagnostics-15-02040-v2 (1).pdf");
      auto pages = pdf_to_text.doc->pages();
      auto author = pdf_to_text.doc->get_author();
      std::println("pages: {},author: {}", pages, author.to_utf8().data());
    }
};

} // namespace ghost_convert::document_converter
#endif
