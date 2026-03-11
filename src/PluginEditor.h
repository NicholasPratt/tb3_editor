#pragma once

#include "PluginProcessor.h"
#include <juce_gui_basics/juce_gui_basics.h>

class TB3EditorEditor : public juce::AudioProcessorEditor
{
public:
    explicit TB3EditorEditor(TB3EditorProcessor&);
    ~TB3EditorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    TB3EditorProcessor& processorRef;

    // MIDI Device selection
    juce::ComboBox m_midiOutputSelector;
    juce::ComboBox m_midiInputSelector;
    juce::Label m_midiOutputLabel;
    juce::Label m_midiInputLabel;
    juce::TextButton m_refreshMidiButton;
    juce::TextButton m_requestParamsButton;

    // Tab component for sections
    juce::TabbedComponent m_tabs;

    // Synth section components
    struct SynthSection : public juce::Component
    {
        SynthSection(TB3EditorProcessor& p);
        void resized() override;

        TB3EditorProcessor& processor;

        // LFO
        juce::Slider lfoRate, lfoDelay, lfoVcoDepth, lfoVcfDepth, lfoVcaDepth;
        juce::ComboBox lfoWaveform;
        juce::ToggleButton lfoBpmSync, lfoRetrigger;
        juce::Label lfoRateLabel, lfoDelayLabel, lfoVcoDepthLabel, lfoVcfDepthLabel, lfoVcaDepthLabel, lfoWaveformLabel;

        // VCO
        juce::Slider vcoSawLevel, vcoSqrLevel, vcoSinLevel, vcoNoiseWhite, vcoNoisePink, vcoRingLevel;
        juce::ToggleButton vcoSawOn, vcoSqrOn;
        juce::Label vcoSawLabel, vcoSqrLabel, vcoSinLabel, vcoNoiseWhiteLabel, vcoNoisePinkLabel, vcoRingLevelLabel;

        // VCF
        juce::Slider vcfCutoff, vcfResonance, vcfEnvDepth, vcfKeyFollow;
        juce::Slider vcfAttack, vcfDecay, vcfSustain, vcfRelease;
        juce::Label vcfCutoffLabel, vcfResonanceLabel, vcfEnvDepthLabel, vcfKeyFollowLabel;
        juce::Label vcfAttackLabel, vcfDecayLabel, vcfSustainLabel, vcfReleaseLabel;

        // VCA
        juce::Slider vcaAttack, vcaDecay, vcaSustain, vcaRelease, vcaVolume;
        juce::Label vcaVolumeLabel, vcaAttackLabel, vcaDecayLabel, vcaSustainLabel, vcaReleaseLabel;

        // APVTS attachments
        std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>> sliderAttachments;
        std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment>> comboAttachments;
        std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>> buttonAttachments;
    };

    // Effects section components
    struct EffectsSection : public juce::Component
    {
        EffectsSection(TB3EditorProcessor& p);
        void resized() override;

        TB3EditorProcessor& processor;

        // Distortion
        juce::ComboBox distType;
        juce::Slider distDrive, distTone, distBottom, distColor, distMix;
        juce::Label distTypeLabel, distDriveLabel, distToneLabel, distBottomLabel, distColorLabel, distMixLabel;

        // EFX1
        juce::ComboBox efx1Type;
        juce::Slider efx1Param1, efx1Param2, efx1Param3, efx1Param4, efx1Mix;
        juce::Label efx1TypeLabel, efx1Param1Label, efx1Param2Label, efx1Param3Label, efx1Param4Label, efx1MixLabel;

        // EFX2
        juce::ComboBox efx2Type;
        juce::Slider efx2Param1, efx2Param2, efx2Param3, efx2Param4, efx2Mix;
        juce::Label efx2TypeLabel, efx2Param1Label, efx2Param2Label, efx2Param3Label, efx2Param4Label, efx2MixLabel;

        void updateEfx1Labels();
        void updateEfx2Labels();

        std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>> sliderAttachments;
        std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment>> comboAttachments;
    };

    std::unique_ptr<SynthSection> m_synthSection;
    std::unique_ptr<EffectsSection> m_effectsSection;

    void refreshMidiDevices();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(TB3EditorEditor)
};
