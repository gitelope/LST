
#include "Chorus.hpp"
#include <cassert>
#include <string>

namespace lst
{

Chorus::Chorus(Source & input, double dryGain, size_t wavetableSize, InterpolationStrategy interpolationStrategy)
:mixer(1.) // master gain = 1. set dry and wet gains.
,multiTapDelay(input, interpolationStrategy)
,sineTable(wavetableSize, interpolationStrategy)
{
    GenerateWavetable(WaveShape::SINE,sineTable);
    mixer.AddSource(input,dryGain);
}
std::vector<double> Chorus::out() const
{
    return outputBuffer;
}
void Chorus::Render(long long /*time*/, size_t /*uniqueTaskNumber*/)
{
    outputBuffer = mixer.out();
}
void Chorus::PrepareToPlay(double /*sampleRate*/, std::size_t framesPerBuffer)
{
    ResetHistory();
    outputBuffer.resize(framesPerBuffer);
}
std::vector<Source *> Chorus::children()
{
    return {&mixer};
    // everything else is grand-children and great-grandchildren
}
void Chorus::ReserveMaximumDelayInSeconds(double seconds)
{
    multiTapDelay.ReserveMaximumDelayInSeconds(seconds);
}
void Chorus::CreateNewTap(double gain, double baseDelay/*seconds*/, double chorusDepth/*seconds*/, double modulationFrequency/*Hz*/)
{
    if(chorusDepth>baseDelay) throw std::invalid_argument("Chorus depth is greater than base delay.");

    multiTapDelay.ReserveMaximumDelayInSeconds(baseDelay+chorusDepth);

    chorusTaps.emplace_back(baseDelay,
                            chorusDepth,
                            modulationFrequency,
                            sineTable,
                            multiTapDelay);
    mixer.AddSource(chorusTaps.back(),gain);
}
void Chorus::CreateNewTapWithWaveform(double gain, double baseDelay/*seconds*/, double chorusDepth/*seconds*/, double modulationFrequency/*Hz*/, LookupTable & waveform)
{
    //preconditions
    assert(chorusDepth<=baseDelay);

    multiTapDelay.ReserveMaximumDelayInSeconds(baseDelay+chorusDepth);

    chorusTaps.emplace_back(baseDelay,
                            chorusDepth,
                            modulationFrequency,
                            waveform,
                            multiTapDelay);

    mixer.AddSource(chorusTaps.back(),gain);
}
void Chorus::ResetHistory()
{
    multiTapDelay.Reset();  //  <---------------
}
std::string Chorus::serialized() const
{
    std::string output = "Chorus\n";
    std::size_t i = 0;
    for(auto const & eachTap : chorusTaps)
    {
        output.append(std::to_string(i++)+" ");
        output.append(eachTap.serialized());
    }
    return output;
}

} // namespace lst
