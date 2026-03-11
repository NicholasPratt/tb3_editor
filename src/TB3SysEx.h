#pragma once

#include <juce_core/juce_core.h>
#include <juce_audio_basics/juce_audio_basics.h>
#include <cstdint>
#include <vector>
#include <functional>

namespace tb3
{

// Roland TB-3 SysEx constants
constexpr uint8_t SYSEX_START = 0xF0;
constexpr uint8_t SYSEX_END = 0xF7;
constexpr uint8_t ROLAND_ID = 0x41;
constexpr uint8_t DEVICE_ID = 0x10;  // Default device ID
constexpr uint8_t MODEL_ID[] = {0x00, 0x00, 0x7B};  // TB-3
constexpr uint8_t CMD_DT1 = 0x12;  // Data Set 1
constexpr uint8_t CMD_RQ1 = 0x11;  // Data Request 1

// Address bases for parameter categories
namespace Address
{
    constexpr uint32_t SYSTEM      = 0x01000000;
    constexpr uint32_t LFO         = 0x10000000;
    constexpr uint32_t CV_OFFSET   = 0x10000200;
    constexpr uint32_t CROSS_MOD   = 0x10000400;
    constexpr uint32_t RING_MOD    = 0x10000600;
    constexpr uint32_t VCO         = 0x10000800;
    constexpr uint32_t VCF         = 0x10000A00;
    constexpr uint32_t VCA         = 0x10000C00;
    constexpr uint32_t DISTORTION  = 0x10000E00;
    constexpr uint32_t EFX1        = 0x10001000;
    constexpr uint32_t EFX2        = 0x10001200;
    constexpr uint32_t PARAM_ASSIGN = 0x10001400;
    constexpr uint32_t PATTERN     = 0x30000000;
}

class TB3SysEx
{
public:
    TB3SysEx();

    // Set device ID (0-16, default 16 = 0x10)
    void setDeviceId(uint8_t deviceId);
    uint8_t getDeviceId() const { return m_deviceId; }

    // Build SysEx message for setting a parameter
    juce::MidiMessage createParameterMessage(uint32_t address, uint8_t value) const;
    juce::MidiMessage createParameterMessage(uint32_t address, uint8_t msb, uint8_t lsb) const;

    // Build SysEx message for requesting parameter data
    juce::MidiMessage createRequestMessage(uint32_t address, uint32_t size) const;

    // Parse incoming SysEx message
    struct ParsedMessage
    {
        bool valid = false;
        uint32_t address = 0;
        std::vector<uint8_t> data;
    };
    ParsedMessage parseMessage(const juce::MidiMessage& message) const;

    // Callback for received parameter changes
    using ParameterCallback = std::function<void(uint32_t address, const std::vector<uint8_t>& data)>;
    void setParameterCallback(ParameterCallback callback) { m_parameterCallback = callback; }

    // Process incoming MIDI message
    void processIncomingMessage(const juce::MidiMessage& message);

private:
    uint8_t m_deviceId = DEVICE_ID;
    ParameterCallback m_parameterCallback;

    // Calculate Roland checksum
    static uint8_t calculateChecksum(const uint8_t* data, size_t length);

    // Convert 32-bit address to 4 bytes
    static std::array<uint8_t, 4> addressToBytes(uint32_t address);
};

} // namespace tb3
