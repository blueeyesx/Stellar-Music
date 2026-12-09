cmake_minimum_required(VERSION 3.28)
project(stellar_music LANGUAGES CXX ASM)
include(SymbianApp)

symbian_add_executable(stellar_music app.cc ui.cc)
target_link_libraries(stellar_music PRIVATE
  Symbian::WindowServer
  Symbian::Gdi
  Symbian::AudioStream
)
symbian_publish_executable(stellar_music UID3 0xe000a102)
symbian_enable_native_leaves(stellar_music SOURCES app.cc)
