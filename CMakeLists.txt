cmake_minimum_required(VERSION 3.23)
project(tiny_cli LANGUAGES CXX)

# Library
add_library(tiny_cli STATIC src/lib/tinycli.cpp)
add_library(tiny_cli::tiny_cli ALIAS tiny_cli)
target_compile_features(tiny_cli PUBLIC cxx_std_20)
target_include_directories(tiny_cli PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src/lib)
target_compile_options(tiny_cli PRIVATE -Wall;-Wextra;-Werror)

# Examples
function(add_cli_example target_name)
  add_executable(${target_name} src/examples/${target_name}.cpp)
  target_compile_options(${target_name} PRIVATE -Wall;-Wextra;-Werror)
  target_link_libraries(${target_name} PRIVATE tiny_cli::tiny_cli)
  target_link_options(${target_name} PRIVATE $<$<CONFIG:Release>:-Wl,--gc-sections;-Wl,--as-needed;-s>)
  set_property(TARGET ${target_name} PROPERTY INTERPROCEDURAL_OPTIMIZATION_RELEASE TRUE)
endfunction()

add_cli_example(example1)
