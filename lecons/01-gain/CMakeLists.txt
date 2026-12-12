# Lecon 1 : le plugin Gain
# Ce fichier dit a CMake "fabrique un plugin VST3 avec ces fichiers-la".

juce_add_plugin(Ecole01Gain
    COMPANY_NAME "Foudre Audio"
    PRODUCT_NAME "Ecole 01 Gain"          # le nom qu'Ableton affichera
    PLUGIN_MANUFACTURER_CODE Foud          # 4 lettres : la "signature" de Foudre Audio
    PLUGIN_CODE Ec01                       # 4 lettres : unique pour chaque plugin
    FORMATS VST3
    IS_SYNTH FALSE                         # c'est un effet, pas un instrument
    NEEDS_MIDI_INPUT FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE)

target_sources(Ecole01Gain PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp)

target_compile_definitions(Ecole01Gain PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0)

if(MSVC)
    target_compile_options(Ecole01Gain PRIVATE /utf-8)   # pour que les accents s'affichent bien
endif()

target_link_libraries(Ecole01Gain
    PRIVATE
        foudre::core
        juce::juce_audio_utils
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags)
