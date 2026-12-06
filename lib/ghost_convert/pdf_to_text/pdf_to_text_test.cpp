#include "pdf_to_text.hpp"
#include <gtest/gtest.h>

using GhostConvert::DocumentConverter::PdfToText;
TEST(PdfToText, extract) {
  PdfToText pdf_to_text;
  PdfToText::extract(pdf_to_text);
}
