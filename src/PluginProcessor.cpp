#include "PluginProcessor.h"
#include "PluginEditor.h"

TB3EditorProcessor::TB3EditorProcessor()
    : AudioProcessor(BusesProperties()
                         .withInput("Input", juce::AudioChannelSet::stereo(), true)
                         .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      m_apvts(*this, nullptr, juce::Identifier("TB3Parameters"), m_tb3Params.createParameterLayout())
{
    // Create and register parameter listener
    m_parameterListener = std::make_unique<ParameterListener>(*this);
    for (const auto& param : m_tb3Params.getAllParameters())
    {
        m_apvts.addParameterListener(param.id, m_parameterListener.get());
    }

    // Set up SysEx callback for incoming messages
    m_sysex.setParameterCallback([this](uint32_t address, const std::vector<uint8_t>& data) {
        // Find parameter by address and update APVTS
        if (auto* paramDef = m_tb3Params.findByAddress(address))
        {
            if (!data.empty())
            {
                float value = static_cast<float>(data[0]);
                if (auto* param = m_apvts.getParameter(paramDef->id))
                {
                    param->setValueNotifyingHost(param->convertTo0to1(value));
                }
            }
        }
    });
}

TB3EditorProcessor::~TB3EditorProcessor()
{
    for (const auto& param : m_tb3Params.getAllParameters())
    {
        m_apvts.removeParameterListener(param.id, m_parameterListener.get());
    }
}

const juce::String TB3EditorProcessor::getName() const
{
    return JucePlugin_Name;
}

bool TB3EditorProcessor::acceptsMidi() const { return true; }
bool TB3EditorProcessor::producesMidi() const { return true; }
bool TB3EditorProcessor::isMidiEffect() const { return true; }
double TB3EditorProcessor::getTailLengthSeconds() const { return 0.0; }

int TB3EditorProcessor::getNumPrograms() { return 1; }
int TB3EditorProcessor::getCurrentProgram() { return 0; }
void TB3EditorProcessor::setCurrentProgram(int) {}
const juce::String TB3EditorProcessor::getProgramName(int) { return {}; }
void TB3EditorProcessor::changeProgramName(int, const juce::String&) {}

void TB3EditorProcessor::prepareToPlay(double, int)
{
}

void TB3EditorProcessor::releaseResources()
{
}

bool TB3EditorProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    // MIDI effect - just pass through audio
    return layouts.getMainInputChannelSet() == layouts.getMainOutputChannelSet();
}

void TB3EditorProcessor::processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer& midiMessages)
{
    // Pass through audio unchanged
    juce::ScopedNoDenormals noDenormals;

    // Process incoming MIDI for SysEx
    for (const auto metadata : midiMessages)
    {
        auto message = metadata.getMessage();
        if (message.isSysEx())
        {
            m_sysex.processIncomingMessage(message);
        }
    }

    // Add pending SysEx to output
    {
        juce::ScopedLock lock(m_midiLock);
        midiMessages.addEvents(m_pendingSysEx, 0, -1, 0);
        m_pendingSysEx.clear();
    }
}

bool TB3EditorProcessor::hasEditor() const
{
    return true;
}

juce::AudioProcessorEditor* TB3EditorProcessor::createEditor()
{
    return new TB3EditorEditor(*this);
}

void TB3EditorProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = m_apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void TB3EditorProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, sizeInBytes));
    if (xml && xml->hasTagName(m_apvts.state.getType()))
    {
        m_apvts.replaceState(juce::ValueTree::fromXml(*xml));
    }
}

void TB3EditorProcessor::ParameterListener::parameterChanged(const juce::String& parameterID, float newValue)
{
    // Find the parameter definition
    auto* paramDef = owner.m_tb3Params.findById(parameterID.toStdString());
    if (!paramDef)
        return;

    // Create SysEx message
    juce::MidiMessage sysexMsg;

    switch (paramDef->type)
    {
        case tb3::ParamType::Switch:
        case tb3::ParamType::Value7Bit:
        case tb3::ParamType::Enum:
            sysexMsg = owner.m_sysex.createParameterMessage(paramDef->address,
                                                             static_cast<uint8_t>(newValue));
            break;

        case tb3::ParamType::Value14Bit:
        {
            int value = static_cast<int>(newValue);
            uint8_t msb = (value >> 4) & 0x0F;
            uint8_t lsb = value & 0x0F;
            sysexMsg = owner.m_sysex.createParameterMessage(paramDef->address, msb, lsb);
            break;
        }
    }

    // Queue for sending
    {
        juce::ScopedLock lock(owner.m_midiLock);
        owner.m_pendingSysEx.addEvent(sysexMsg, 0);
    }

    // Also send directly to MIDI output if available
    if (owner.m_midiOutput)
    {
        owner.m_midiOutput->sendMessageNow(sysexMsg);
    }
}

void TB3EditorProcessor::setMidiOutput(const juce::String& deviceName)
{
    m_midiOutput.reset();

    auto devices = juce::MidiOutput::getAvailableDevices();
    for (const auto& device : devices)
    {
        if (device.name == deviceName)
        {
            m_midiOutput = juce::MidiOutput::openDevice(device.identifier);
            break;
        }
    }
}

void TB3EditorProcessor::setMidiInput(const juce::String& deviceName)
{
    m_midiInput.reset();

    auto devices = juce::MidiInput::getAvailableDevices();
    for (const auto& device : devices)
    {
        if (device.name == deviceName)
        {
            m_midiInput = juce::MidiInput::openDevice(device.identifier, nullptr);
            if (m_midiInput)
                m_midiInput->start();
            break;
        }
    }
}

juce::StringArray TB3EditorProcessor::getMidiOutputDevices() const
{
    juce::StringArray result;
    for (const auto& device : juce::MidiOutput::getAvailableDevices())
    {
        result.add(device.name);
    }
    return result;
}

juce::StringArray TB3EditorProcessor::getMidiInputDevices() const
{
    juce::StringArray result;
    for (const auto& device : juce::MidiInput::getAvailableDevices())
    {
        result.add(device.name);
    }
    return result;
}

void TB3EditorProcessor::requestAllParameters()
{
    // Request synth parameters block (10 00 00 00, size ~0x16 00)
    auto requestMsg = m_sysex.createRequestMessage(tb3::Address::LFO, 0x1600);

    if (m_midiOutput)
    {
        m_midiOutput->sendMessageNow(requestMsg);
    }

    juce::ScopedLock lock(m_midiLock);
    m_pendingSysEx.addEvent(requestMsg, 0);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new TB3EditorProcessor();
}
