#include "pdf_to_text.hpp"
#include <filesystem>
#include <memory>
#include <poppler/cpp/poppler-document.h>
#include <print>

using ghost_convert::document_converter::pdf_to_text;

auto pdf_to_text::load_from_file(const std::filesystem::path &file_path)
    -> std::unique_ptr<poppler::document> {
  std::unique_ptr<poppler::document> doc(poppler::document::load_from_file(file_path));
  return doc;
}

auto pdf_to_text::convert(pdf_to_text &pdf_to_text,
                          const std::filesystem::path &pdf_file_path,
                          const std::filesystem::path &text_file_path) -> void {

  pdf_to_text.doc = pdf_to_text::load_from_file(pdf_file_path);
  auto pages = pdf_to_text.doc->pages();
  auto author = pdf_to_text.doc->get_author();
  std::println("pages: {},author: {}", pages, author.to_utf8().data());
}
