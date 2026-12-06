#include "pdf_to_text.hpp"
#include <gtest/gtest.h>

using ghost_convert::document_converter::pdf_to_text;

TEST(pdf_to_text, extract) {
  pdf_to_text pdf_to_text;
  pdf_to_text::convert(
      pdf_to_text, "/home/hp/Downloads/diagnostics-15-02040-v2 (1).pdf", "");
}
