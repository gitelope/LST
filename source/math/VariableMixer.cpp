
#include "VariableMixer.hpp"
#include <cassert>

namespace lst
{

VariableMixer::VariableMixer (Source & masterGain)
:masterGain (masterGain)
{}

void VariableMixer::AddSource (Source & source, Source & gain)
{
    soundSources.push_back(&source);
    gains.push_back(&gain);
}

void VariableMixer::Render (long long /*time*/, size_t samplesRequested)
{
    assert (gains.size() == soundSources.size());
    ZeroBuffer();
    const auto masterGainOut = masterGain.out();
    for(std::size_t i=0; i<soundSources.size(); i++)
    {
        AddToBuffer (soundSources[i]->out(),
                     gains[i]->out(),
                     masterGainOut,
                     samplesRequested);
    }
}
std::vector<double> VariableMixer::out() const
{
    return output;
}
std::vector<Source *> VariableMixer::children()
{
    auto result = std::vector<Source *>(soundSources.size() + gains.size() + 1);

    size_t i = 0;
    for (auto const & eachGain : gains)
    {
        result[i++] = eachGain;
    }
    for (auto const & eachSoundSource : soundSources)
    {
        result[i++] = eachSoundSource;
    }
    result[i++] = &masterGain;
    return result;
    
};

void VariableMixer::AddToBuffer (std::vector<double> const & signal,
                                 std::vector<double> const & channelGain,
                                 std::vector<double> const & masterGain_,
                                 size_t samplesRequested)
{
    assert (samplesRequested <= output.size());

    for(std::size_t i=0; i < samplesRequested; ++i)
    {
        output[i] +=  masterGain_[i] * channelGain[i] * signal[i];
    }
}
void VariableMixer::ZeroBuffer()
{
    for (auto & eachSample : output) eachSample = 0;
}
void VariableMixer::PrepareToPlay (double /*sampleRate*/, std::size_t framesPerBuffer)
{
    output.resize (framesPerBuffer);
}

} // namespace lst
