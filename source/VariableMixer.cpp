
#include "VariableMixer.h"
#include "Constant.h"
#include <cassert>

VariableMixer::VariableMixer()
:
sampleRate(0),
masterGain(std::make_shared<Constant>(1.))
{}

void VariableMixer::AddSource(SharedSource & source, SharedSource & gain)
{
    assert(source != nullptr);
    assert(gain != nullptr);
    soundSources.push_back(source);
    gains.push_back(gain);
}
void VariableMixer::SetMasterGain(SharedSource & masterGain)
{
    assert(masterGain != nullptr);
    this->masterGain = masterGain;
}
void VariableMixer::SetChannelGain(size_t channel, SharedSource & gain)
{
    assert(channel <= gains.size() && gains.size()==soundSources.size());
        gains[channel] = gain;
}
void VariableMixer::Render(long long time)
{
    assert(gains.size() == soundSources.size());
    assert(masterGain!=nullptr);
    ZeroBuffer();
    auto const masterGainOut = masterGain->out();
    for(std::size_t i=0; i<soundSources.size(); i++)
    {
        AddToBuffer(soundSources.at(i)->out(),gains.at(i)->out(),masterGainOut);
    }
}
std::vector<double> VariableMixer::out() const
{
    return buffer;
}
std::vector<Source *> VariableMixer::children()
{
    auto result = std::vector<Source *>(soundSources.size() + gains.size() + 1);

    size_t i = 0;
    for (auto const & eachGain : gains)
    {
        result[i++] = eachGain.get();
    }
    for (auto const & eachSoundSource : soundSources)
    {
        result[i++] = eachSoundSource.get();
    }
    result[i++] = masterGain.get();
    return result;
    
};

void VariableMixer::AddToBuffer(std::vector<double> const & signal, std::vector<double> const & channelGain, std::vector<double> const &  masterGain)
{
    for(std::size_t i=0; i < buffer.size(); i++)
    {
        buffer.at(i) +=  masterGain[i] * channelGain[i] * signal[i];
    }
}
void VariableMixer::ZeroBuffer()
{
    for(auto & eachSample : buffer) eachSample = 0;
}
void VariableMixer::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    this->sampleRate = sampleRate;
    buffer.resize(framesPerBuffer);
}
