cmake_minimum_required(VERSION 3.23)
project(tiny_cli LANGUAGES CXX)

# Options
option(TINYCLI_BUILD_TESTS       "Build unit tests" ${PROJECT_IS_TOP_LEVEL})
option(TINYCLI_BUILD_EXAMPLES    "Build examples"   ${PROJECT_IS_TOP_LEVEL})
option(TINYCLI_ENABLE_SANITIZERS "Build with sanitizers" OFF)

# Helpers
set(IS_GCC      "$<CXX_COMPILER_ID:GNU>")
set(IS_CLANG    "$<CXX_COMPILER_ID:Clang>")
set(IS_MSVC     "$<CXX_COMPILER_ID:MSVC>")
set(IS_NOT_MSVC "$<NOT:${IS_MSVC}>")
set(IS_X86      "$<IN_LIST:$<LOWER_CASE:${CMAKE_SYSTEM_PROCESSOR}>,x86_64;amd64;i386;i486;i586;i686>")

function(enable_sanitizers target)
  target_compile_options(${target} PUBLIC $<$<OR:${IS_GCC},${IS_CLANG}>:-fsanitize=address,undefined;-fno-omit-frame-pointer;-fno-sanitize-recover=undefined>)
  target_link_options(${target} PUBLIC $<$<OR:${IS_GCC},${IS_CLANG}>:-fsanitize=address,undefined>)
endfunction()

# Library
add_library(tiny_cli STATIC src/lib/tinycli.cpp)
add_library(tiny_cli::tiny_cli ALIAS tiny_cli)
target_compile_features(tiny_cli PUBLIC cxx_std_20)
target_include_directories(tiny_cli PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src/lib)
target_compile_options(tiny_cli PRIVATE $<${IS_NOT_MSVC}:-Wall;-Wextra;-Wpedantic;-Werror>)

# Examples
if (TINYCLI_BUILD_EXAMPLES)
  function(add_cli_example target_name)
    add_executable(${target_name} src/examples/${target_name}.cpp)
    target_compile_options(${target_name} PRIVATE $<${IS_NOT_MSVC}:-Wall;-Wextra;-Wpedantic;-Werror>)
    target_link_libraries(${target_name} PRIVATE tiny_cli::tiny_cli)
    target_link_options(${target_name} PRIVATE $<$<CONFIG:Release>:-Wl,--gc-sections;-Wl,--as-needed;-s>)
    set_property(TARGET ${target_name} PROPERTY INTERPROCEDURAL_OPTIMIZATION_RELEASE TRUE)
  endfunction()

  add_cli_example(example1)
endif()

# Tests
if (TINYCLI_BUILD_TESTS)
  add_executable(tinycli.tests
    src/tests/doctest.cpp)
  target_compile_options(tinycli.tests PRIVATE $<${IS_NOT_MSVC}:-Wall;-Wextra;-Wpedantic;-Werror>)
  target_link_options(tinycli.tests PRIVATE $<$<CONFIG:Release>:-Wl,--gc-sections;-Wl,--as-needed;-s>)
  set_property(TARGET tinycli.tests PROPERTY INTERPROCEDURAL_OPTIMIZATION_RELEASE TRUE)
endif()

# Sanitizers
if (ENCODEC_ENABLE_SANITIZERS)
endif()
