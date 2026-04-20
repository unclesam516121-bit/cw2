# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles/appcoursework2_autogen.dir/AutogenUsed.txt"
  "CMakeFiles/appcoursework2_autogen.dir/ParseCache.txt"
  "appcoursework2_autogen"
  )
endif()
