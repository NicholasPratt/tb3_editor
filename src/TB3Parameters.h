#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "TB3SysEx.h"
#include <map>
#include <string>

namespace tb3
{

// Parameter value types
enum class ParamType
{
    Switch,     // 0-1
    Value7Bit,  // 0-127
    Value14Bit, // Two 4-bit nibbles
    Enum        // Enumerated values
};

struct ParameterDef
{
    std::string id;
    std::string name;
    std::string category;
    uint32_t address;
    ParamType type;
    int minValue;
    int maxValue;
    int defaultValue;
    std::vector<std::string> enumValues;  // For enum types
};

class TB3Parameters
{
public:
    TB3Parameters();

    // Get all parameter definitions
    const std::vector<ParameterDef>& getAllParameters() const { return m_parameters; }

    // Find parameter by ID
    const ParameterDef* findById(const std::string& id) const;

    // Find parameter by address
    const ParameterDef* findByAddress(uint32_t address) const;

    // Create JUCE AudioProcessorValueTreeState parameters
    juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout() const;

private:
    std::vector<ParameterDef> m_parameters;
    std::map<std::string, size_t> m_idIndex;
    std::map<uint32_t, size_t> m_addressIndex;

    void initializeParameters();
    void addParameter(ParameterDef param);
};

} // namespace tb3
