#include "pdf_to_text.hpp"
#include <filesystem>
#include <memory>
#include <poppler/cpp/poppler-document.h>

using GhostConvert::DocumentConverter::PdfToText;

auto PdfToText::load_from_file(const std::filesystem::path &file_path)
    -> std::unique_ptr<poppler::document> {
  std::unique_ptr<poppler::document> doc(poppler::document::load_from_file(file_path));
  return doc;
}
