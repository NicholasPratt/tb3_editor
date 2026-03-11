#include "PluginEditor.h"

// Per-type parameter names for EFX1 (indices match combo: OFF=0, COMP=1, ...)
// Each entry: {param1, param2, param3, param4, mix}
static const std::vector<std::array<juce::String, 5>> kEfx1ParamNames = {
    {"",          "",          "",          "",          "Mix"},   // OFF
    {"Attack",    "Release",   "Threshold", "Ratio",    "Mix"},   // COMP
    {"Frequency", "Balance",   "LFO Rate",  "Depth",    "Mix"},   // RING MOD
    {"Bit Depth", "Smpl Rate", "Filter",    "Level",    "Mix"},   // BIT CRASH
    {"Rate",      "Depth",     "Waveform",  "Key Sync", "Mix"},   // TREMOLO
    {"Rate",      "Depth",     "Pre-Delay", "Level",    "Mix"},   // CHORUS
    {"Rate",      "Depth",     "Manual",    "Resonance","Mix"},   // FLANGER
    {"Rate",      "Depth",     "Manual",    "Resonance","Mix"},   // PHASER
    {"Time",      "Feedback",  "HF Damp",   "Low Cut",  "Mix"},   // DELAY
    {"Pitch",     "Fine",      "Pre-Delay", "Level",    "Mix"},   // PITCH SHIFT
    {"Low",       "Mid",       "High",      "Mid Freq", "Mix"},   // EQ
};

static const std::vector<std::array<juce::String, 5>> kEfx2ParamNames = {
    {"",          "",          "",          "",          "Mix"},   // OFF
    {"Attack",    "Release",   "Threshold", "Ratio",    "Mix"},   // COMP
    {"Frequency", "Balance",   "LFO Rate",  "Depth",    "Mix"},   // RING MOD
    {"Bit Depth", "Smpl Rate", "Filter",    "Level",    "Mix"},   // BIT CRASH
    {"Rate",      "Depth",     "Waveform",  "Key Sync", "Mix"},   // TREMOLO
    {"Rate",      "Depth",     "Pre-Delay", "Level",    "Mix"},   // CHORUS
    {"Rate",      "Depth",     "Manual",    "Resonance","Mix"},   // FLANGER
    {"Rate",      "Depth",     "Manual",    "Resonance","Mix"},   // PHASER
    {"Time",      "Feedback",  "HF Damp",   "Low Cut",  "Mix"},   // DELAY
    {"Pitch",     "Fine",      "Pre-Delay", "Level",    "Mix"},   // PITCH SHIFT
    {"Low",       "Mid",       "High",      "Mid Freq", "Mix"},   // EQ
    {"Time",      "Pre-Delay", "HF Damp",   "Level",    "Mix"},   // REVERB
};

//==============================================================================
// SynthSection Implementation
//==============================================================================
TB3EditorEditor::SynthSection::SynthSection(TB3EditorProcessor& p)
    : processor(p)
{
    auto& apvts = processor.getAPVTS();

    auto setupRotary = [this, &apvts](juce::Slider& slider, const juce::String& paramId,
                                      juce::Label& label, const juce::String& text) {
        slider.setSliderStyle(juce::Slider::RotaryVerticalDrag);
        slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 50, 18);
        addAndMakeVisible(slider);

        label.setText(text, juce::dontSendNotification);
        label.setJustificationType(juce::Justification::centred);
        addAndMakeVisible(label);

        sliderAttachments.push_back(
            std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
                apvts, paramId, slider));
    };

    auto setupLinear = [this, &apvts](juce::Slider& slider, const juce::String& paramId,
                                       juce::Label& label, const juce::String& text) {
        slider.setSliderStyle(juce::Slider::LinearVertical);
        slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 40, 18);
        addAndMakeVisible(slider);

        label.setText(text, juce::dontSendNotification);
        label.setJustificationType(juce::Justification::centred);
        addAndMakeVisible(label);

        sliderAttachments.push_back(
            std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
                apvts, paramId, slider));
    };

    // LFO
    setupRotary(lfoRate,     "lfo_rate",      lfoRateLabel,     "Rate");
    setupRotary(lfoDelay,    "lfo_delay",     lfoDelayLabel,    "Delay");
    setupRotary(lfoVcoDepth, "lfo_vco_depth", lfoVcoDepthLabel, "VCO Dep");
    setupRotary(lfoVcfDepth, "lfo_vcf_depth", lfoVcfDepthLabel, "VCF Dep");
    setupRotary(lfoVcaDepth, "lfo_vca_depth", lfoVcaDepthLabel, "VCA Dep");

    lfoWaveform.addItemList({"SAW", "SQR", "TRI", "SIN", "S&H"}, 1);
    addAndMakeVisible(lfoWaveform);
    comboAttachments.push_back(
        std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
            apvts, "lfo_waveform", lfoWaveform));
    lfoWaveformLabel.setText("Waveform", juce::dontSendNotification);
    lfoWaveformLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(lfoWaveformLabel);

    lfoBpmSync.setButtonText("BPM Sync");
    addAndMakeVisible(lfoBpmSync);
    buttonAttachments.push_back(
        std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
            apvts, "lfo_bpm_sync", lfoBpmSync));

    lfoRetrigger.setButtonText("Retrigger");
    addAndMakeVisible(lfoRetrigger);
    buttonAttachments.push_back(
        std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
            apvts, "lfo_retrigger", lfoRetrigger));

    // VCO
    setupRotary(vcoSawLevel,   "vco_saw_level",   vcoSawLabel,        "SAW");
    setupRotary(vcoSqrLevel,   "vco_sqr_level",   vcoSqrLabel,        "SQR");
    setupRotary(vcoSinLevel,   "vco_sin_level",   vcoSinLabel,        "SIN");
    setupRotary(vcoNoiseWhite, "vco_noise_white", vcoNoiseWhiteLabel, "Noise W");
    setupRotary(vcoNoisePink,  "vco_noise_pink",  vcoNoisePinkLabel,  "Noise P");
    setupRotary(vcoRingLevel,  "vco_ring_level",  vcoRingLevelLabel,  "Ring");

    vcoSawOn.setButtonText("SAW On");
    addAndMakeVisible(vcoSawOn);
    buttonAttachments.push_back(
        std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
            apvts, "vco_saw_on", vcoSawOn));

    vcoSqrOn.setButtonText("SQR On");
    addAndMakeVisible(vcoSqrOn);
    buttonAttachments.push_back(
        std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
            apvts, "vco_sqr_on", vcoSqrOn));

    // VCF
    setupRotary(vcfCutoff,    "vcf_cutoff",    vcfCutoffLabel,    "Cutoff");
    setupRotary(vcfResonance, "vcf_resonance", vcfResonanceLabel, "Res");
    setupRotary(vcfEnvDepth,  "vcf_env_depth", vcfEnvDepthLabel,  "Env Dep");
    setupRotary(vcfKeyFollow, "vcf_key_follow",vcfKeyFollowLabel, "Key Flw");
    setupLinear(vcfAttack,    "vcf_attack",    vcfAttackLabel,    "A");
    setupLinear(vcfDecay,     "vcf_decay",     vcfDecayLabel,     "D");
    setupLinear(vcfSustain,   "vcf_sustain",   vcfSustainLabel,   "S");
    setupLinear(vcfRelease,   "vcf_release",   vcfReleaseLabel,   "R");

    // VCA
    setupRotary(vcaVolume,  "vca_volume",  vcaVolumeLabel,  "Volume");
    setupLinear(vcaAttack,  "vca_attack",  vcaAttackLabel,  "A");
    setupLinear(vcaDecay,   "vca_decay",   vcaDecayLabel,   "D");
    setupLinear(vcaSustain, "vca_sustain", vcaSustainLabel, "S");
    setupLinear(vcaRelease, "vca_release", vcaReleaseLabel, "R");
}

void TB3EditorEditor::SynthSection::resized()
{
    auto bounds = getLocalBounds().reduced(10);
    const int labelH  = 18;
    const int rowH    = 90;
    const int gap     = 8;
    const int knobW   = 65;
    const int linearW = 48;

    // --- LFO Row ---
    {
        auto row = bounds.removeFromTop(rowH);
        auto labelRow = row.removeFromTop(labelH);

        // labels
        lfoRateLabel    .setBounds(labelRow.removeFromLeft(knobW));
        lfoDelayLabel   .setBounds(labelRow.removeFromLeft(knobW));
        lfoVcoDepthLabel.setBounds(labelRow.removeFromLeft(knobW));
        lfoVcfDepthLabel.setBounds(labelRow.removeFromLeft(knobW));
        lfoVcaDepthLabel.setBounds(labelRow.removeFromLeft(knobW));
        lfoWaveformLabel.setBounds(labelRow.removeFromLeft(90));

        // controls
        lfoRate    .setBounds(row.removeFromLeft(knobW));
        lfoDelay   .setBounds(row.removeFromLeft(knobW));
        lfoVcoDepth.setBounds(row.removeFromLeft(knobW));
        lfoVcfDepth.setBounds(row.removeFromLeft(knobW));
        lfoVcaDepth.setBounds(row.removeFromLeft(knobW));
        lfoWaveform.setBounds(row.removeFromLeft(90).reduced(0, 22));
        lfoBpmSync .setBounds(row.removeFromLeft(80).reduced(0, 25));
        lfoRetrigger.setBounds(row.removeFromLeft(80).reduced(0, 25));
    }

    bounds.removeFromTop(gap);

    // --- VCO Row ---
    {
        auto row = bounds.removeFromTop(rowH);
        auto labelRow = row.removeFromTop(labelH);

        vcoSawLabel      .setBounds(labelRow.removeFromLeft(knobW));
        vcoSqrLabel      .setBounds(labelRow.removeFromLeft(knobW));
        vcoSinLabel      .setBounds(labelRow.removeFromLeft(knobW));
        vcoNoiseWhiteLabel.setBounds(labelRow.removeFromLeft(knobW));
        vcoNoisePinkLabel .setBounds(labelRow.removeFromLeft(knobW));
        vcoRingLevelLabel .setBounds(labelRow.removeFromLeft(knobW));

        vcoSawLevel  .setBounds(row.removeFromLeft(knobW));
        vcoSqrLevel  .setBounds(row.removeFromLeft(knobW));
        vcoSinLevel  .setBounds(row.removeFromLeft(knobW));
        vcoNoiseWhite.setBounds(row.removeFromLeft(knobW));
        vcoNoisePink .setBounds(row.removeFromLeft(knobW));
        vcoRingLevel .setBounds(row.removeFromLeft(knobW));
        vcoSawOn     .setBounds(row.removeFromLeft(80).reduced(0, 25));
        vcoSqrOn     .setBounds(row.removeFromLeft(80).reduced(0, 25));
    }

    bounds.removeFromTop(gap);

    // --- VCF Row ---
    {
        auto row = bounds.removeFromTop(rowH + 20);
        auto labelRow = row.removeFromTop(labelH);

        vcfCutoffLabel   .setBounds(labelRow.removeFromLeft(knobW));
        vcfResonanceLabel.setBounds(labelRow.removeFromLeft(knobW));
        vcfEnvDepthLabel .setBounds(labelRow.removeFromLeft(knobW));
        vcfKeyFollowLabel.setBounds(labelRow.removeFromLeft(knobW));
        labelRow.removeFromLeft(10); // gap before ADSR
        vcfAttackLabel .setBounds(labelRow.removeFromLeft(linearW));
        vcfDecayLabel  .setBounds(labelRow.removeFromLeft(linearW));
        vcfSustainLabel.setBounds(labelRow.removeFromLeft(linearW));
        vcfReleaseLabel.setBounds(labelRow.removeFromLeft(linearW));

        vcfCutoff   .setBounds(row.removeFromLeft(knobW));
        vcfResonance.setBounds(row.removeFromLeft(knobW));
        vcfEnvDepth .setBounds(row.removeFromLeft(knobW));
        vcfKeyFollow.setBounds(row.removeFromLeft(knobW));
        row.removeFromLeft(10);
        vcfAttack .setBounds(row.removeFromLeft(linearW));
        vcfDecay  .setBounds(row.removeFromLeft(linearW));
        vcfSustain.setBounds(row.removeFromLeft(linearW));
        vcfRelease.setBounds(row.removeFromLeft(linearW));
    }

    bounds.removeFromTop(gap);

    // --- VCA Row ---
    {
        auto row = bounds.removeFromTop(rowH + 20);
        auto labelRow = row.removeFromTop(labelH);

        vcaVolumeLabel .setBounds(labelRow.removeFromLeft(knobW));
        labelRow.removeFromLeft(10 + knobW * 2); // spacing to ADSR
        vcaAttackLabel .setBounds(labelRow.removeFromLeft(linearW));
        vcaDecayLabel  .setBounds(labelRow.removeFromLeft(linearW));
        vcaSustainLabel.setBounds(labelRow.removeFromLeft(linearW));
        vcaReleaseLabel.setBounds(labelRow.removeFromLeft(linearW));

        vcaVolume.setBounds(row.removeFromLeft(knobW));
        row.removeFromLeft(10 + knobW * 2);
        vcaAttack .setBounds(row.removeFromLeft(linearW));
        vcaDecay  .setBounds(row.removeFromLeft(linearW));
        vcaSustain.setBounds(row.removeFromLeft(linearW));
        vcaRelease.setBounds(row.removeFromLeft(linearW));
    }
}

//==============================================================================
// EffectsSection Implementation
//==============================================================================
TB3EditorEditor::EffectsSection::EffectsSection(TB3EditorProcessor& p)
    : processor(p)
{
    auto& apvts = processor.getAPVTS();

    auto setupSlider = [this, &apvts](juce::Slider& slider, const juce::String& paramId,
                                       juce::Label& label, const juce::String& text) {
        slider.setSliderStyle(juce::Slider::RotaryVerticalDrag);
        slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 50, 18);
        addAndMakeVisible(slider);

        label.setText(text, juce::dontSendNotification);
        label.setJustificationType(juce::Justification::centred);
        addAndMakeVisible(label);

        sliderAttachments.push_back(
            std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
                apvts, paramId, slider));
    };

    // Distortion - fixed labels
    distType.addItemList({"OFF", "DIST1", "DIST2", "DIST3", "DIST4", "DIST5",
                          "FUZZ1", "FUZZ2", "FUZZ3", "FUZZ4", "FUZZ5",
                          "OD1", "OD2", "OD3", "OD4", "OD5",
                          "CRUSH1", "CRUSH2", "CRUSH3", "CRUSH4", "CRUSH5",
                          "FEED1", "FEED2", "FEED3", "FEED4"}, 1);
    addAndMakeVisible(distType);
    comboAttachments.push_back(
        std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
            apvts, "dist_type", distType));
    distTypeLabel.setText("Distortion", juce::dontSendNotification);
    distTypeLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(distTypeLabel);

    setupSlider(distDrive,  "dist_drive",  distDriveLabel,  "Drive");
    setupSlider(distTone,   "dist_tone",   distToneLabel,   "Tone");
    setupSlider(distBottom, "dist_bottom", distBottomLabel, "Bottom");
    setupSlider(distColor,  "dist_color",  distColorLabel,  "Color");
    setupSlider(distMix,    "dist_mix",    distMixLabel,    "Mix");

    // EFX1
    efx1Type.addItemList({"OFF", "COMP", "RING MOD", "BIT CRASH", "TREMOLO", "CHORUS",
                          "FLANGER", "PHASER", "DELAY", "PITCH SHIFT", "EQ"}, 1);
    addAndMakeVisible(efx1Type);
    comboAttachments.push_back(
        std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
            apvts, "efx1_type", efx1Type));
    efx1TypeLabel.setText("EFX1", juce::dontSendNotification);
    efx1TypeLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(efx1TypeLabel);

    setupSlider(efx1Param1, "efx1_param1", efx1Param1Label, "");
    setupSlider(efx1Param2, "efx1_param2", efx1Param2Label, "");
    setupSlider(efx1Param3, "efx1_param3", efx1Param3Label, "");
    setupSlider(efx1Param4, "efx1_param4", efx1Param4Label, "");
    setupSlider(efx1Mix,    "efx1_mix",    efx1MixLabel,    "");

    efx1Type.onChange = [this] { updateEfx1Labels(); };
    updateEfx1Labels();

    // EFX2
    efx2Type.addItemList({"OFF", "COMP", "RING MOD", "BIT CRASH", "TREMOLO", "CHORUS",
                          "FLANGER", "PHASER", "DELAY", "PITCH SHIFT", "EQ", "REVERB"}, 1);
    addAndMakeVisible(efx2Type);
    comboAttachments.push_back(
        std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
            apvts, "efx2_type", efx2Type));
    efx2TypeLabel.setText("EFX2", juce::dontSendNotification);
    efx2TypeLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(efx2TypeLabel);

    setupSlider(efx2Param1, "efx2_param1", efx2Param1Label, "");
    setupSlider(efx2Param2, "efx2_param2", efx2Param2Label, "");
    setupSlider(efx2Param3, "efx2_param3", efx2Param3Label, "");
    setupSlider(efx2Param4, "efx2_param4", efx2Param4Label, "");
    setupSlider(efx2Mix,    "efx2_mix",    efx2MixLabel,    "");

    efx2Type.onChange = [this] { updateEfx2Labels(); };
    updateEfx2Labels();
}

void TB3EditorEditor::EffectsSection::updateEfx1Labels()
{
    int idx = efx1Type.getSelectedItemIndex();  // 0-based
    if (idx < 0 || idx >= (int) kEfx1ParamNames.size())
        idx = 0;
    const auto& names = kEfx1ParamNames[(size_t) idx];
    efx1Param1Label.setText(names[0], juce::dontSendNotification);
    efx1Param2Label.setText(names[1], juce::dontSendNotification);
    efx1Param3Label.setText(names[2], juce::dontSendNotification);
    efx1Param4Label.setText(names[3], juce::dontSendNotification);
    efx1MixLabel   .setText(names[4], juce::dontSendNotification);
}

void TB3EditorEditor::EffectsSection::updateEfx2Labels()
{
    int idx = efx2Type.getSelectedItemIndex();
    if (idx < 0 || idx >= (int) kEfx2ParamNames.size())
        idx = 0;
    const auto& names = kEfx2ParamNames[(size_t) idx];
    efx2Param1Label.setText(names[0], juce::dontSendNotification);
    efx2Param2Label.setText(names[1], juce::dontSendNotification);
    efx2Param3Label.setText(names[2], juce::dontSendNotification);
    efx2Param4Label.setText(names[3], juce::dontSendNotification);
    efx2MixLabel   .setText(names[4], juce::dontSendNotification);
}

void TB3EditorEditor::EffectsSection::resized()
{
    auto bounds  = getLocalBounds().reduced(10);
    const int labelH      = 18;
    const int rowH        = 100;
    const int gap         = 8;
    const int knobW       = 65;
    const int typeW       = 110;
    const int sectionLblW = 75;

    // Helper: lay out one effect row with section label, type combo, and 5 labelled knobs
    auto layoutEffectRow = [&](juce::Rectangle<int> row,
                                juce::Label& sectionLbl, juce::ComboBox& typeCombo,
                                juce::Label& p1Lbl, juce::Slider& p1,
                                juce::Label& p2Lbl, juce::Slider& p2,
                                juce::Label& p3Lbl, juce::Slider& p3,
                                juce::Label& p4Lbl, juce::Slider& p4,
                                juce::Label& mxLbl, juce::Slider& mx) {
        auto labelRow = row.removeFromTop(labelH);

        sectionLbl.setBounds(labelRow.removeFromLeft(sectionLblW));
        labelRow.removeFromLeft(typeW);   // skip combo column — no per-type label needed
        p1Lbl.setBounds(labelRow.removeFromLeft(knobW));
        p2Lbl.setBounds(labelRow.removeFromLeft(knobW));
        p3Lbl.setBounds(labelRow.removeFromLeft(knobW));
        p4Lbl.setBounds(labelRow.removeFromLeft(knobW));
        mxLbl.setBounds(labelRow.removeFromLeft(knobW));

        row.removeFromLeft(sectionLblW);
        typeCombo.setBounds(row.removeFromLeft(typeW).reduced(0, 28));
        p1.setBounds(row.removeFromLeft(knobW));
        p2.setBounds(row.removeFromLeft(knobW));
        p3.setBounds(row.removeFromLeft(knobW));
        p4.setBounds(row.removeFromLeft(knobW));
        mx.setBounds(row.removeFromLeft(knobW));
    };

    // Distortion Row
    {
        auto row      = bounds.removeFromTop(rowH);
        auto labelRow = row.removeFromTop(labelH);

        distTypeLabel  .setBounds(labelRow.removeFromLeft(sectionLblW));
        labelRow.removeFromLeft(typeW);
        distDriveLabel .setBounds(labelRow.removeFromLeft(knobW));
        distToneLabel  .setBounds(labelRow.removeFromLeft(knobW));
        distBottomLabel.setBounds(labelRow.removeFromLeft(knobW));
        distColorLabel .setBounds(labelRow.removeFromLeft(knobW));
        distMixLabel   .setBounds(labelRow.removeFromLeft(knobW));

        row.removeFromLeft(sectionLblW);
        distType  .setBounds(row.removeFromLeft(typeW).reduced(0, 28));
        distDrive .setBounds(row.removeFromLeft(knobW));
        distTone  .setBounds(row.removeFromLeft(knobW));
        distBottom.setBounds(row.removeFromLeft(knobW));
        distColor .setBounds(row.removeFromLeft(knobW));
        distMix   .setBounds(row.removeFromLeft(knobW));
    }

    bounds.removeFromTop(gap);

    // EFX1 Row
    layoutEffectRow(bounds.removeFromTop(rowH),
                    efx1TypeLabel, efx1Type,
                    efx1Param1Label, efx1Param1,
                    efx1Param2Label, efx1Param2,
                    efx1Param3Label, efx1Param3,
                    efx1Param4Label, efx1Param4,
                    efx1MixLabel,    efx1Mix);

    bounds.removeFromTop(gap);

    // EFX2 Row
    layoutEffectRow(bounds.removeFromTop(rowH),
                    efx2TypeLabel, efx2Type,
                    efx2Param1Label, efx2Param1,
                    efx2Param2Label, efx2Param2,
                    efx2Param3Label, efx2Param3,
                    efx2Param4Label, efx2Param4,
                    efx2MixLabel,    efx2Mix);
}

//==============================================================================
// Main Editor Implementation
//==============================================================================
TB3EditorEditor::TB3EditorEditor(TB3EditorProcessor& p)
    : AudioProcessorEditor(p),
      processorRef(p),
      m_tabs(juce::TabbedButtonBar::TabsAtTop)
{
    setSize(700, 500);

    // MIDI Device selectors
    m_midiOutputLabel.setText("MIDI Out:", juce::dontSendNotification);
    addAndMakeVisible(m_midiOutputLabel);
    addAndMakeVisible(m_midiOutputSelector);

    m_midiInputLabel.setText("MIDI In:", juce::dontSendNotification);
    addAndMakeVisible(m_midiInputLabel);
    addAndMakeVisible(m_midiInputSelector);

    m_refreshMidiButton.setButtonText("Refresh");
    m_refreshMidiButton.onClick = [this] { refreshMidiDevices(); };
    addAndMakeVisible(m_refreshMidiButton);

    m_requestParamsButton.setButtonText("Request All");
    m_requestParamsButton.onClick = [this] { processorRef.requestAllParameters(); };
    addAndMakeVisible(m_requestParamsButton);

    m_midiOutputSelector.onChange = [this] {
        processorRef.setMidiOutput(m_midiOutputSelector.getText());
    };

    m_midiInputSelector.onChange = [this] {
        processorRef.setMidiInput(m_midiInputSelector.getText());
    };

    // Create sections
    m_synthSection = std::make_unique<SynthSection>(processorRef);
    m_effectsSection = std::make_unique<EffectsSection>(processorRef);

    // Tabs
    m_tabs.addTab("Synth", juce::Colours::darkgrey, m_synthSection.get(), false);
    m_tabs.addTab("Effects", juce::Colours::darkgrey, m_effectsSection.get(), false);
    addAndMakeVisible(m_tabs);

    refreshMidiDevices();
}

TB3EditorEditor::~TB3EditorEditor()
{
}

void TB3EditorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colours::black);

    g.setColour(juce::Colours::white);
    g.setFont(20.0f);
    g.drawText("TB-3 Editor", 10, 5, 200, 30, juce::Justification::left);
}

void TB3EditorEditor::resized()
{
    auto bounds = getLocalBounds();

    // Top bar for MIDI devices
    auto topBar = bounds.removeFromTop(40);
    topBar.removeFromLeft(120); // Space for title

    m_midiOutputLabel.setBounds(topBar.removeFromLeft(60));
    m_midiOutputSelector.setBounds(topBar.removeFromLeft(150).reduced(2));
    topBar.removeFromLeft(10);

    m_midiInputLabel.setBounds(topBar.removeFromLeft(50));
    m_midiInputSelector.setBounds(topBar.removeFromLeft(150).reduced(2));
    topBar.removeFromLeft(10);

    m_refreshMidiButton.setBounds(topBar.removeFromLeft(70).reduced(2));
    m_requestParamsButton.setBounds(topBar.removeFromLeft(90).reduced(2));

    // Tabs fill the rest
    m_tabs.setBounds(bounds);
}

void TB3EditorEditor::refreshMidiDevices()
{
    m_midiOutputSelector.clear();
    m_midiInputSelector.clear();

    auto outputs = processorRef.getMidiOutputDevices();
    for (int i = 0; i < outputs.size(); ++i)
        m_midiOutputSelector.addItem(outputs[i], i + 1);

    auto inputs = processorRef.getMidiInputDevices();
    for (int i = 0; i < inputs.size(); ++i)
        m_midiInputSelector.addItem(inputs[i], i + 1);
}
