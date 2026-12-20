#include <cstring>
#ifdef __MINGW32__
#include <intrin.h>
#endif
#define JUCE_GLOBAL_MODULE_SETTINGS_INCLUDED 1
#define JUCE_WEB_BROWSER 0
#define JUCE_USE_CURL 0
#define JUCE_USE_FLAC 0
#define JUCE_USE_OGGVORBIS 1
#define JUCE_VST3_CAN_REPLACE_VST2 0
#define JUCE_DISPLAY_SPLASH_SCREEN 0
#define JUCE_STANDALONE_APPLICATION JucePlugin_Build_Standalone
#define JucePlugin_Build_VST3 1
#ifdef APP
#undef JucePlugin_Build_VST3
#define JucePlugin_Build_VST3 0
#define JucePlugin_Build_Standalone 1
#else
#define JucePlugin_Build_Standalone 0
#endif
#define JucePlugin_IsSynth 1
#define JucePlugin_IsMidiEffect 0
#define JucePlugin_ManufacturerCode 0x4776506C
#define JucePlugin_PluginCode 0x47765031
#define JucePlugin_ProducesMidiOutput 1
#define JucePlugin_WantsMidiInput 1
#define JucePlugin_EditorRequiresKeyboardFocus 1
#define JucePlugin_Name "Groove Pilot"
#define JucePlugin_Desc "Groove Pilot"
#define JucePlugin_Manufacturer "Groove Pilot"
#define JucePlugin_ManufacturerWebsite ""
#define JucePlugin_ManufacturerEmail ""
#define JucePlugin_Version 4.0.0
#define JucePlugin_VersionString "4.0.0"
#define JucePlugin_VersionCode 0x40000
#define JucePlugin_Vst3Category "Instrument|Drum"
#define JucePlugin_VSTUniqueID JucePlugin_PluginCode
#define JUCE_MODULE_AVAILABLE_juce_audio_utils 1
#define JUCE_MODULE_AVAILABLE_juce_audio_devices 1
#define JUCE_MODULE_AVAILABLE_juce_audio_processors 1
#define JUCE_MODULE_AVAILABLE_juce_audio_formats 1
#define JUCE_MODULE_AVAILABLE_juce_gui_extra 1
#define JUCE_USE_WINDOWS_MEDIA_FORMAT 0
