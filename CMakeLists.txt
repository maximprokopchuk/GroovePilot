cmake_minimum_required(VERSION 3.22)
project(GroovePilot VERSION 6.0.2 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
include(FetchContent)
FetchContent_Declare(JUCE URL "${CMAKE_CURRENT_SOURCE_DIR}/JUCE-8.0.6.tar.gz" URL_HASH SHA256=95752f8e8b37d802b4c10182bc757de7d88f0c8899e879afa8798589be306a11)
FetchContent_MakeAvailable(JUCE)
set(formats VST3 Standalone)
if(APPLE)
 list(APPEND formats AU)
endif()
juce_add_plugin(GroovePilot
 ICON_BIG "${CMAKE_CURRENT_SOURCE_DIR}/packaging/icon.png" EDITOR_WANTS_KEYBOARD_FOCUS TRUE
 COMPANY_NAME "Groove Pilot" BUNDLE_ID "music.groovepilot.instrument"
 PLUGIN_MANUFACTURER_CODE GvPl PLUGIN_CODE GvP1
 IS_SYNTH TRUE NEEDS_MIDI_INPUT TRUE NEEDS_MIDI_OUTPUT TRUE
 FORMATS ${formats} VST3_CATEGORIES Instrument Drum PRODUCT_NAME "Groove Pilot")
target_sources(GroovePilot PRIVATE main.cpp Language.h editor.h pages.h rhythm.h arranger.h miditools.h)

if(MSVC)
 target_compile_options(GroovePilot PRIVATE /utf-8)
endif()
target_compile_definitions(GroovePilot PUBLIC GP_CMAKE=1 JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0 JUCE_USE_WINDOWS_MEDIA_FORMAT=0)
target_link_libraries(GroovePilot PRIVATE juce::juce_audio_utils)
# Install one shared copy per machine. For a development build, provide
# a copy beside the executable outside signed Apple bundles.
if(NOT APPLE)
 foreach(fmt IN LISTS formats)
  add_custom_command(TARGET GroovePilot_${fmt} POST_BUILD
   COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${CMAKE_CURRENT_SOURCE_DIR}/sound/Live.gpb" "${CMAKE_CURRENT_SOURCE_DIR}/sound/Sessions.gpb" "${CMAKE_CURRENT_SOURCE_DIR}/sound/Tama.gpb" "${CMAKE_CURRENT_SOURCE_DIR}/bank.bin"
    "$<TARGET_FILE_DIR:GroovePilot_${fmt}>")
 endforeach()
endif()
