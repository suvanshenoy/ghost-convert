#include "pdf_to_text.hpp"
#include <filesystem>
#include <memory>
#include <poppler/cpp/poppler-document.h>

using ghost_convert::document_converter::pdf_to_text;

auto pdf_to_text::load_from_file(const std::filesystem::path &file_path)
    -> std::unique_ptr<poppler::document> {
  std::unique_ptr<poppler::document> doc(poppler::document::load_from_file(file_path));
  return doc;
}
