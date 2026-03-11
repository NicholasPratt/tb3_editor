#include "TB3Parameters.h"

namespace tb3
{

TB3Parameters::TB3Parameters()
{
    initializeParameters();
}

void TB3Parameters::addParameter(ParameterDef param)
{
    m_idIndex[param.id] = m_parameters.size();
    m_addressIndex[param.address] = m_parameters.size();
    m_parameters.push_back(std::move(param));
}

const ParameterDef* TB3Parameters::findById(const std::string& id) const
{
    auto it = m_idIndex.find(id);
    if (it != m_idIndex.end())
        return &m_parameters[it->second];
    return nullptr;
}

const ParameterDef* TB3Parameters::findByAddress(uint32_t address) const
{
    auto it = m_addressIndex.find(address);
    if (it != m_addressIndex.end())
        return &m_parameters[it->second];
    return nullptr;
}

void TB3Parameters::initializeParameters()
{
    // === LFO Parameters (10 00 00 xx) ===
    addParameter({"lfo_rate", "LFO Rate", "LFO", Address::LFO | 0x00, ParamType::Value7Bit, 0, 127, 64, {}});
    addParameter({"lfo_delay", "LFO Delay", "LFO", Address::LFO | 0x01, ParamType::Value7Bit, 0, 127, 0, {}});
    addParameter({"lfo_waveform", "LFO Waveform", "LFO", Address::LFO | 0x02, ParamType::Enum, 0, 4, 0,
                  {"SAW", "SQR", "TRI", "SIN", "S&H"}});
    addParameter({"lfo_vco_depth", "LFO VCO Depth", "LFO", Address::LFO | 0x03, ParamType::Value7Bit, 0, 127, 0, {}});
    addParameter({"lfo_vcf_depth", "LFO VCF Depth", "LFO", Address::LFO | 0x04, ParamType::Value7Bit, 0, 127, 0, {}});
    addParameter({"lfo_vca_depth", "LFO VCA Depth", "LFO", Address::LFO | 0x05, ParamType::Value7Bit, 0, 127, 0, {}});
    addParameter({"lfo_bpm_sync", "LFO BPM Sync", "LFO", Address::LFO | 0x06, ParamType::Switch, 0, 1, 0, {}});
    addParameter({"lfo_retrigger", "LFO Retrigger", "LFO", Address::LFO | 0x07, ParamType::Switch, 0, 1, 0, {}});

    // === VCO Parameters (10 00 08 xx) ===
    addParameter({"vco_saw_level", "SAW Level", "VCO", Address::VCO | 0x00, ParamType::Value7Bit, 0, 127, 127, {}});
    addParameter({"vco_sqr_level", "SQR Level", "VCO", Address::VCO | 0x01, ParamType::Value7Bit, 0, 127, 0, {}});
    addParameter({"vco_sin_level", "SIN Level", "VCO", Address::VCO | 0x02, ParamType::Value7Bit, 0, 127, 0, {}});
    addParameter({"vco_noise_white", "White Noise", "VCO", Address::VCO | 0x03, ParamType::Value7Bit, 0, 127, 0, {}});
    addParameter({"vco_noise_pink", "Pink Noise", "VCO", Address::VCO | 0x04, ParamType::Value7Bit, 0, 127, 0, {}});
    addParameter({"vco_ring_level", "Ring Level", "VCO", Address::VCO | 0x05, ParamType::Value7Bit, 0, 127, 0, {}});
    addParameter({"vco_saw_on", "SAW On", "VCO", Address::VCO | 0x06, ParamType::Switch, 0, 1, 1, {}});
    addParameter({"vco_sqr_on", "SQR On", "VCO", Address::VCO | 0x07, ParamType::Switch, 0, 1, 0, {}});

    // === VCF Parameters (10 00 0A xx) ===
    addParameter({"vcf_cutoff", "Cutoff", "VCF", Address::VCF | 0x00, ParamType::Value7Bit, 0, 127, 127, {}});
    addParameter({"vcf_resonance", "Resonance", "VCF", Address::VCF | 0x01, ParamType::Value7Bit, 0, 127, 0, {}});
    addParameter({"vcf_env_depth", "Env Depth", "VCF", Address::VCF | 0x02, ParamType::Value7Bit, 0, 127, 64, {}});
    addParameter({"vcf_attack", "Filter Attack", "VCF", Address::VCF | 0x04, ParamType::Value7Bit, 0, 127, 0, {}});
    addParameter({"vcf_decay", "Filter Decay", "VCF", Address::VCF | 0x05, ParamType::Value7Bit, 0, 127, 64, {}});
    addParameter({"vcf_sustain", "Filter Sustain", "VCF", Address::VCF | 0x06, ParamType::Value7Bit, 0, 127, 0, {}});
    addParameter({"vcf_release", "Filter Release", "VCF", Address::VCF | 0x07, ParamType::Value7Bit, 0, 127, 32, {}});
    addParameter({"vcf_key_follow", "Key Follow", "VCF", Address::VCF | 0x08, ParamType::Value7Bit, 0, 127, 0, {}});

    // === VCA Parameters (10 00 0C xx) ===
    addParameter({"vca_attack", "Amp Attack", "VCA", Address::VCA | 0x00, ParamType::Value7Bit, 0, 127, 0, {}});
    addParameter({"vca_decay", "Amp Decay", "VCA", Address::VCA | 0x01, ParamType::Value7Bit, 0, 127, 64, {}});
    addParameter({"vca_sustain", "Amp Sustain", "VCA", Address::VCA | 0x02, ParamType::Value7Bit, 0, 127, 127, {}});
    addParameter({"vca_release", "Amp Release", "VCA", Address::VCA | 0x03, ParamType::Value7Bit, 0, 127, 32, {}});
    addParameter({"vca_volume", "Master Volume", "VCA", Address::VCA | 0x04, ParamType::Value7Bit, 0, 127, 100, {}});

    // === Distortion Parameters (10 00 0E xx) ===
    addParameter({"dist_type", "Distortion Type", "Distortion", Address::DISTORTION | 0x00, ParamType::Enum, 0, 24, 0,
                  {"OFF", "DIST1", "DIST2", "DIST3", "DIST4", "DIST5",
                   "FUZZ1", "FUZZ2", "FUZZ3", "FUZZ4", "FUZZ5",
                   "OD1", "OD2", "OD3", "OD4", "OD5",
                   "CRUSH1", "CRUSH2", "CRUSH3", "CRUSH4", "CRUSH5",
                   "FEED1", "FEED2", "FEED3", "FEED4"}});
    addParameter({"dist_drive", "Drive", "Distortion", Address::DISTORTION | 0x01, ParamType::Value7Bit, 0, 127, 64, {}});
    addParameter({"dist_tone", "Tone", "Distortion", Address::DISTORTION | 0x02, ParamType::Value7Bit, 0, 127, 64, {}});
    addParameter({"dist_bottom", "Bottom", "Distortion", Address::DISTORTION | 0x03, ParamType::Value7Bit, 0, 127, 64, {}});
    addParameter({"dist_color", "Color", "Distortion", Address::DISTORTION | 0x04, ParamType::Value7Bit, 0, 127, 64, {}});
    addParameter({"dist_mix", "Dry/Wet", "Distortion", Address::DISTORTION | 0x05, ParamType::Value7Bit, 0, 127, 127, {}});

    // === EFX1 Parameters (10 00 10 xx) ===
    addParameter({"efx1_type", "EFX1 Type", "EFX1", Address::EFX1 | 0x00, ParamType::Enum, 0, 10, 0,
                  {"OFF", "COMP", "RING MOD", "BIT CRASH", "TREMOLO", "CHORUS",
                   "FLANGER", "PHASER", "DELAY", "PITCH SHIFT", "EQ"}});
    addParameter({"efx1_param1", "EFX1 Param 1", "EFX1", Address::EFX1 | 0x01, ParamType::Value7Bit, 0, 127, 64, {}});
    addParameter({"efx1_param2", "EFX1 Param 2", "EFX1", Address::EFX1 | 0x02, ParamType::Value7Bit, 0, 127, 64, {}});
    addParameter({"efx1_param3", "EFX1 Param 3", "EFX1", Address::EFX1 | 0x03, ParamType::Value7Bit, 0, 127, 64, {}});
    addParameter({"efx1_param4", "EFX1 Param 4", "EFX1", Address::EFX1 | 0x04, ParamType::Value7Bit, 0, 127, 64, {}});
    addParameter({"efx1_mix", "EFX1 Dry/Wet", "EFX1", Address::EFX1 | 0x05, ParamType::Value7Bit, 0, 127, 127, {}});

    // === EFX2 Parameters (10 00 12 xx) ===
    addParameter({"efx2_type", "EFX2 Type", "EFX2", Address::EFX2 | 0x00, ParamType::Enum, 0, 11, 0,
                  {"OFF", "COMP", "RING MOD", "BIT CRASH", "TREMOLO", "CHORUS",
                   "FLANGER", "PHASER", "DELAY", "PITCH SHIFT", "EQ", "REVERB"}});
    addParameter({"efx2_param1", "EFX2 Param 1", "EFX2", Address::EFX2 | 0x01, ParamType::Value7Bit, 0, 127, 64, {}});
    addParameter({"efx2_param2", "EFX2 Param 2", "EFX2", Address::EFX2 | 0x02, ParamType::Value7Bit, 0, 127, 64, {}});
    addParameter({"efx2_param3", "EFX2 Param 3", "EFX2", Address::EFX2 | 0x03, ParamType::Value7Bit, 0, 127, 64, {}});
    addParameter({"efx2_param4", "EFX2 Param 4", "EFX2", Address::EFX2 | 0x04, ParamType::Value7Bit, 0, 127, 64, {}});
    addParameter({"efx2_mix", "EFX2 Dry/Wet", "EFX2", Address::EFX2 | 0x05, ParamType::Value7Bit, 0, 127, 127, {}});

    // === Param Assign (10 00 14 xx) ===
    addParameter({"portamento", "Portamento", "Assign", Address::PARAM_ASSIGN | 0x00, ParamType::Value7Bit, 0, 127, 0, {}});
    addParameter({"bend_range", "Bend Range", "Assign", Address::PARAM_ASSIGN | 0x01, ParamType::Value7Bit, 0, 24, 2, {}});
    addParameter({"accent", "Accent", "Assign", Address::PARAM_ASSIGN | 0x02, ParamType::Value7Bit, 0, 127, 64, {}});
}

juce::AudioProcessorValueTreeState::ParameterLayout TB3Parameters::createParameterLayout() const
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    for (const auto& def : m_parameters)
    {
        switch (def.type)
        {
            case ParamType::Switch:
                params.push_back(std::make_unique<juce::AudioParameterBool>(
                    juce::ParameterID{def.id, 1},
                    def.name,
                    def.defaultValue != 0));
                break;

            case ParamType::Value7Bit:
            case ParamType::Value14Bit:
                params.push_back(std::make_unique<juce::AudioParameterInt>(
                    juce::ParameterID{def.id, 1},
                    def.name,
                    def.minValue,
                    def.maxValue,
                    def.defaultValue));
                break;

            case ParamType::Enum:
            {
                juce::StringArray choices;
                for (const auto& v : def.enumValues)
                    choices.add(v);
                params.push_back(std::make_unique<juce::AudioParameterChoice>(
                    juce::ParameterID{def.id, 1},
                    def.name,
                    choices,
                    def.defaultValue));
                break;
            }
        }
    }

    return {params.begin(), params.end()};
}

} // namespace tb3
