cmake_minimum_required(VERSION 3.28)
project(stellar_music_audio_test LANGUAGES CXX ASM)
include(SymbianApp)

symbian_add_executable(stellar_music_audio_test audio_test.cpp ui.cc)
target_link_libraries(stellar_music_audio_test PRIVATE
  Symbian::WindowServer
  Symbian::Gdi
  Symbian::AudioStream
)
symbian_publish_executable(stellar_music_audio_test UID3 0xe000a103)
symbian_enable_native_leaves(stellar_music_audio_test SOURCES audio_test.cpp)
