# The native build: the game C compiled with TARGET_PSX=0 by the host compiler and linked as one
# program. It is optional and separate from the PS1 build: no PS1 target depends on it and it is
# not part of `all`. tools/build/native.py lays out its sources and namespaces.
#
#   native_game    every C unit of the native images, each image in its own namespace; a port
#                  links this with its own platform
#   native         native_game linked with the generated stub platform (native/stub_platform.c)
#   native-report  builds what compiles, writes native-report.json (what blocks the link) and
#                  prints the counts; `make native` runs it
include(CheckLanguage)
check_language(C)
if(CMAKE_C_COMPILER AND EXISTS "${ROOT}/.venv/bin/python")
  enable_language(C)
  execute_process(
    COMMAND "${ROOT}/.venv/bin/python" "${TOOLS}/build/native.py" emit --output-dir "${BLD}/native" --images-dir "${BLD}/images"
    WORKING_DIRECTORY "${ROOT}"
    RESULT_VARIABLE _native_rc
  )
  if(NOT _native_rc EQUAL 0)
    message(FATAL_ERROR "native.py emit failed (${_native_rc})")
  endif()
  file(GLOB _symbol_tables CONFIGURE_DEPENDS "${ROOT}/config/symbols/*.toml")
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
    ${_symbol_tables} "${ROOT}/config/link.toml" "${TOOLS}/build/native.py")
  file(STRINGS "${BLD}/native/sources.tsv" _native_rows)
  set(_native_sources "")
  foreach(row IN LISTS _native_rows)
    string(REPLACE "\t" ";" row "${row}")
    list(GET row 0 _wrapper)
    list(GET row 1 _unit_dir)
    list(APPEND _native_sources "${_wrapper}")
    set_property(SOURCE "${_wrapper}" PROPERTY INCLUDE_DIRECTORIES "${_unit_dir}")
  endforeach()
  set(_native_errors
    $<$<NOT:$<C_COMPILER_ID:MSVC>>:-funsigned-char -Werror=int-conversion
      -Werror=incompatible-pointer-types -Werror=return-type -Werror=implicit-function-declaration>
    $<$<C_COMPILER_ID:MSVC>:/J>)
  add_library(native_game OBJECT EXCLUDE_FROM_ALL ${_native_sources})
  target_include_directories(native_game PUBLIC "${ROOT}/src" "${ROOT}/include")
  # The SDK headers with the PS1's 32-bit long spelled for a host (native.py), ahead of the verbatim ones.
  target_include_directories(native_game SYSTEM PUBLIC "${BLD}/native/psyq" "${ROOT}/include/psyq")
  target_compile_definitions(native_game PUBLIC TARGET_PSX=0 LANGUAGE_C _LANGUAGE_C)
  target_compile_options(native_game PRIVATE ${_native_errors})
  set_target_properties(native_game PROPERTIES C_STANDARD 90 C_EXTENSIONS ON)
  # The slot runtime includes only the host C library: the game's include folders shadow <stdio.h>.
  add_library(native_slots OBJECT EXCLUDE_FROM_ALL "${BLD}/native/slots.c")
  target_compile_options(native_slots PRIVATE ${_native_errors})
  set_target_properties(native_slots PROPERTIES C_STANDARD 90 C_EXTENSIONS ON)
  add_library(native_stub OBJECT EXCLUDE_FROM_ALL "${BLD}/native/stub_platform.c")
  target_compile_options(native_stub PRIVATE ${_native_errors}
    $<$<NOT:$<C_COMPILER_ID:MSVC>>:-fno-builtin-csqrt>)
  set_target_properties(native_stub PROPERTIES C_STANDARD 90 C_EXTENSIONS ON)
  add_executable(native EXCLUDE_FROM_ALL)
  set_target_properties(native PROPERTIES OUTPUT_NAME "bof3-native")
  target_link_libraries(native PRIVATE native_game native_slots native_stub)
  file(GENERATE OUTPUT "${BLD}/native/objects.txt" CONTENT "$<JOIN:$<TARGET_OBJECTS:native_game>;$<TARGET_OBJECTS:native_slots>,\n>\n")
  file(GENERATE OUTPUT "${BLD}/native/stub-objects.txt" CONTENT "$<JOIN:$<TARGET_OBJECTS:native_stub>,\n>\n")
  add_custom_target(native-smoke
    COMMAND $<TARGET_FILE:native>
    DEPENDS native
    WORKING_DIRECTORY "${ROOT}"
    VERBATIM
  )
  add_custom_target(native-report
    COMMAND "${ROOT}/.venv/bin/python" "${TOOLS}/build/native.py" report --build-dir "${BLD}" --nm "${CMAKE_NM}" --cmake "${CMAKE_COMMAND}"
    DEPENDS native_stub
    WORKING_DIRECTORY "${ROOT}"
    VERBATIM
  )
endif()
