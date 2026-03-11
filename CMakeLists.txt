cmake_minimum_required(VERSION 3.22)

project(TB3Editor VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(JUCE)

juce_add_plugin(TB3Editor
    COMPANY_NAME "TB3Editor"
    PLUGIN_MANUFACTURER_CODE Tb3E
    PLUGIN_CODE Tb3e
    FORMATS VST3 Standalone
    PRODUCT_NAME "TB3 Editor"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT TRUE
    IS_MIDI_EFFECT TRUE
    EDITOR_WANTS_KEYBOARD_FOCUS TRUE
)

target_sources(TB3Editor
    PRIVATE
        src/PluginProcessor.cpp
        src/PluginEditor.cpp
        src/TB3SysEx.cpp
        src/TB3Parameters.cpp
)

target_include_directories(TB3Editor
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_compile_definitions(TB3Editor
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
        JUCE_DISPLAY_SPLASH_SCREEN=0
)

target_link_libraries(TB3Editor
    PRIVATE
        juce::juce_audio_utils
        juce::juce_audio_devices
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)
