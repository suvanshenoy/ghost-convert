target("test")
  set_kind("shared")
  add_files("$(projectdir)/lib/ghost_convert/file_finder/*_test.cpp")
  add_files("$(projectdir)/lib/ghost_convert/json_to_text/*_test.cpp")
