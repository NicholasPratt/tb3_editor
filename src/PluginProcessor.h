#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_devices/juce_audio_devices.h>
#include "TB3SysEx.h"
#include "TB3Parameters.h"

class TB3EditorProcessor : public juce::AudioProcessor
{
public:
    TB3EditorProcessor();
    ~TB3EditorProcessor() override;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;

    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int index, const juce::String& newName) override;

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    // Access to APVTS
    juce::AudioProcessorValueTreeState& getAPVTS() { return m_apvts; }

    // TB-3 specific
    tb3::TB3SysEx& getSysEx() { return m_sysex; }
    tb3::TB3Parameters& getParameters() { return m_tb3Params; }

    // MIDI device management
    void setMidiOutput(const juce::String& deviceName);
    void setMidiInput(const juce::String& deviceName);
    juce::StringArray getMidiOutputDevices() const;
    juce::StringArray getMidiInputDevices() const;

    // Request all parameters from TB-3
    void requestAllParameters();

private:
    tb3::TB3Parameters m_tb3Params;
    tb3::TB3SysEx m_sysex;
    juce::AudioProcessorValueTreeState m_apvts;

    std::unique_ptr<juce::MidiOutput> m_midiOutput;
    std::unique_ptr<juce::MidiInput> m_midiInput;

    // Queue for outgoing SysEx messages
    juce::MidiBuffer m_pendingSysEx;
    juce::CriticalSection m_midiLock;

    // Parameter listener
    struct ParameterListener : public juce::AudioProcessorValueTreeState::Listener
    {
        TB3EditorProcessor& owner;
        ParameterListener(TB3EditorProcessor& o) : owner(o) {}
        void parameterChanged(const juce::String& parameterID, float newValue) override;
    };
    std::unique_ptr<ParameterListener> m_parameterListener;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(TB3EditorProcessor)
};
