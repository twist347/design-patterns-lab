cmake_minimum_required(VERSION 3.21)
project(design_patterns_lab LANGUAGES C CXX)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_subdirectory(c/idioms/language)
add_subdirectory(c/idioms/interfaces/opaque_pointer)
add_subdirectory(c/idioms/interfaces/callback_context)
add_subdirectory(c/idioms/interfaces/manual_vtable)
add_subdirectory(c/idioms/interfaces/tagged_union)
add_subdirectory(c/idioms/resource_management/cleanup_goto)

add_subdirectory(cpp/behavioral/strategy)
add_subdirectory(cpp/behavioral/template_method)
add_subdirectory(cpp/structural/adapter)
add_subdirectory(cpp/creational/factory_method)
add_subdirectory(cpp/creational/singleton)
add_subdirectory(cpp/structural/decorator)
add_subdirectory(cpp/structural/facade)
