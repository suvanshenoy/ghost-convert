#include "json_to_text.hpp"
#include <gtest/gtest.h>

using ghost_convert::data_converter::json_to_text;
using ghost_convert::utility::file_reader;
using ghost_convert::utility::file_writer;

TEST(json_to_text, convert) {
  file_reader file_reader;
  file_writer file_writer;
  json_to_text::convert(
      file_reader, file_writer, "/home/hp/session.json", "/home/hp/session.txt");
}
