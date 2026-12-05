#include "json_to_text.hpp"
#include <gtest/gtest.h>

using GhostConvert::DataConverter::JsonToText;
using GhostConvert::Utility::FileReader;
using GhostConvert::Utility::FileWriter;

TEST(JsonToText, convert) {
  FileReader file_reader;
  FileWriter file_writer;
  JsonToText::convert(
      file_reader, file_writer, "/home/hp/session.json", "/home/hp/session.txt");
}
