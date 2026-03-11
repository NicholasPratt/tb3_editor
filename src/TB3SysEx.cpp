#include "TB3SysEx.h"

namespace tb3
{

TB3SysEx::TB3SysEx()
{
}

void TB3SysEx::setDeviceId(uint8_t deviceId)
{
    m_deviceId = deviceId & 0x1F;  // Device ID is 5 bits (0-31)
}

uint8_t TB3SysEx::calculateChecksum(const uint8_t* data, size_t length)
{
    uint8_t sum = 0;
    for (size_t i = 0; i < length; ++i)
    {
        sum += data[i];
    }
    return (128 - (sum & 0x7F)) & 0x7F;
}

std::array<uint8_t, 4> TB3SysEx::addressToBytes(uint32_t address)
{
    return {
        static_cast<uint8_t>((address >> 24) & 0x7F),
        static_cast<uint8_t>((address >> 16) & 0x7F),
        static_cast<uint8_t>((address >> 8) & 0x7F),
        static_cast<uint8_t>(address & 0x7F)
    };
}

juce::MidiMessage TB3SysEx::createParameterMessage(uint32_t address, uint8_t value) const
{
    auto addr = addressToBytes(address);

    // Build message: F0 41 [dev] 00 00 7B 12 [addr x4] [data] [checksum] F7
    std::vector<uint8_t> sysex;
    sysex.reserve(14);

    sysex.push_back(SYSEX_START);
    sysex.push_back(ROLAND_ID);
    sysex.push_back(m_deviceId);
    sysex.push_back(MODEL_ID[0]);
    sysex.push_back(MODEL_ID[1]);
    sysex.push_back(MODEL_ID[2]);
    sysex.push_back(CMD_DT1);
    sysex.push_back(addr[0]);
    sysex.push_back(addr[1]);
    sysex.push_back(addr[2]);
    sysex.push_back(addr[3]);
    sysex.push_back(value & 0x7F);

    // Calculate checksum over address and data
    uint8_t checksumData[] = {addr[0], addr[1], addr[2], addr[3], static_cast<uint8_t>(value & 0x7F)};
    sysex.push_back(calculateChecksum(checksumData, 5));

    sysex.push_back(SYSEX_END);

    return juce::MidiMessage::createSysExMessage(sysex.data(), static_cast<int>(sysex.size()));
}

juce::MidiMessage TB3SysEx::createParameterMessage(uint32_t address, uint8_t msb, uint8_t lsb) const
{
    auto addr = addressToBytes(address);

    std::vector<uint8_t> sysex;
    sysex.reserve(15);

    sysex.push_back(SYSEX_START);
    sysex.push_back(ROLAND_ID);
    sysex.push_back(m_deviceId);
    sysex.push_back(MODEL_ID[0]);
    sysex.push_back(MODEL_ID[1]);
    sysex.push_back(MODEL_ID[2]);
    sysex.push_back(CMD_DT1);
    sysex.push_back(addr[0]);
    sysex.push_back(addr[1]);
    sysex.push_back(addr[2]);
    sysex.push_back(addr[3]);
    sysex.push_back(msb & 0x0F);  // 14-bit value: upper 4 bits
    sysex.push_back(lsb & 0x0F);  // lower 4 bits

    uint8_t checksumData[] = {addr[0], addr[1], addr[2], addr[3],
                               static_cast<uint8_t>(msb & 0x0F),
                               static_cast<uint8_t>(lsb & 0x0F)};
    sysex.push_back(calculateChecksum(checksumData, 6));

    sysex.push_back(SYSEX_END);

    return juce::MidiMessage::createSysExMessage(sysex.data(), static_cast<int>(sysex.size()));
}

juce::MidiMessage TB3SysEx::createRequestMessage(uint32_t address, uint32_t size) const
{
    auto addr = addressToBytes(address);
    auto sizeBytes = addressToBytes(size);

    std::vector<uint8_t> sysex;
    sysex.reserve(17);

    sysex.push_back(SYSEX_START);
    sysex.push_back(ROLAND_ID);
    sysex.push_back(m_deviceId);
    sysex.push_back(MODEL_ID[0]);
    sysex.push_back(MODEL_ID[1]);
    sysex.push_back(MODEL_ID[2]);
    sysex.push_back(CMD_RQ1);
    sysex.push_back(addr[0]);
    sysex.push_back(addr[1]);
    sysex.push_back(addr[2]);
    sysex.push_back(addr[3]);
    sysex.push_back(sizeBytes[0]);
    sysex.push_back(sizeBytes[1]);
    sysex.push_back(sizeBytes[2]);
    sysex.push_back(sizeBytes[3]);

    uint8_t checksumData[] = {addr[0], addr[1], addr[2], addr[3],
                               sizeBytes[0], sizeBytes[1], sizeBytes[2], sizeBytes[3]};
    sysex.push_back(calculateChecksum(checksumData, 8));

    sysex.push_back(SYSEX_END);

    return juce::MidiMessage::createSysExMessage(sysex.data(), static_cast<int>(sysex.size()));
}

TB3SysEx::ParsedMessage TB3SysEx::parseMessage(const juce::MidiMessage& message) const
{
    ParsedMessage result;

    if (!message.isSysEx())
        return result;

    auto* data = message.getSysExData();
    int size = message.getSysExDataSize();

    // Minimum size: header(6) + command(1) + address(4) + data(1) + checksum(1) = 13
    // Note: getSysExData() excludes F0 and F7
    if (size < 12)
        return result;

    // Verify Roland ID and model
    if (data[0] != ROLAND_ID)
        return result;

    // Check model ID
    if (data[2] != MODEL_ID[0] || data[3] != MODEL_ID[1] || data[4] != MODEL_ID[2])
        return result;

    // Check for DT1 command (we only parse incoming data, not requests)
    if (data[5] != CMD_DT1)
        return result;

    // Extract address
    result.address = (static_cast<uint32_t>(data[6]) << 24) |
                     (static_cast<uint32_t>(data[7]) << 16) |
                     (static_cast<uint32_t>(data[8]) << 8) |
                     static_cast<uint32_t>(data[9]);

    // Extract data (everything between address and checksum)
    int dataStart = 10;
    int dataEnd = size - 1;  // Exclude checksum

    for (int i = dataStart; i < dataEnd; ++i)
    {
        result.data.push_back(data[i]);
    }

    // Verify checksum
    std::vector<uint8_t> checksumInput;
    for (int i = 6; i < dataEnd; ++i)
    {
        checksumInput.push_back(data[i]);
    }

    uint8_t expectedChecksum = calculateChecksum(checksumInput.data(), checksumInput.size());
    if (data[dataEnd] != expectedChecksum)
        return result;

    result.valid = true;
    return result;
}

void TB3SysEx::processIncomingMessage(const juce::MidiMessage& message)
{
    auto parsed = parseMessage(message);
    if (parsed.valid && m_parameterCallback)
    {
        m_parameterCallback(parsed.address, parsed.data);
    }
}

} // namespace tb3
