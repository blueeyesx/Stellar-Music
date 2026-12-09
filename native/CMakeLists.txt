cmake_minimum_required(VERSION 3.28)
project(stellar_music LANGUAGES CXX ASM)
include(SymbianApp)

# Stable diagnostic app: deliberately does not link any audio library.
symbian_add_executable(stellar_music app.cc ui.cc)
target_link_libraries(stellar_music PRIVATE
  Symbian::WindowServer
  Symbian::Gdi
)
symbian_publish_executable(stellar_music UID3 0xe000a102)
symbian_enable_native_leaves(stellar_music SOURCES app.cc)

# Isolated MDA PCM test. AudioStream is linked only into this separate SIS.
symbian_add_executable(stellar_music_audio_test audio_test.cpp ui.cc)
target_link_libraries(stellar_music_audio_test PRIVATE
  Symbian::WindowServer
  Symbian::Gdi
  Symbian::AudioStream
)
symbian_publish_executable(stellar_music_audio_test UID3 0xe000a103)
symbian_enable_native_leaves(stellar_music_audio_test SOURCES audio_test.cpp)
