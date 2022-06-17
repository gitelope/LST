
#include "TabPlay.hpp"
#include <cassert>
#include <cmath>

// a non-interpolating wavetable player (plays one sample per sample)
// speed dependent on sample rate

namespace lst
{

TabPlay::TabPlay (LookupTable & table, bool repeat)
:wavetable (table)
,sampleIndex (0)
,repeat (repeat)
{}

void TabPlay::Render (long long /*time*/, size_t samplesRequested)
{
    assert (samplesRequested <= buffer.size());
    for (size_t i=0; i < samplesRequested; ++i)
    {
        if (sampleIndex >= wavetable.size())
        {
            if (repeat)
            {
                //wrap phase before retrieving samples
                sampleIndex -= wavetable.size();
                buffer[i] = wavetable.amplitudeViaWholeNumberSample (sampleIndex++);
            }
            else
            {
                buffer[i] = 0; // return silence
            }
        }
        else
        {
            // retrieve samples
            buffer[i] = wavetable.amplitudeViaWholeNumberSample (sampleIndex++);
        }
    }
}

std::vector<double> TabPlay::out() const
{
    return buffer;
}
void TabPlay::PrepareToPlay(double /*sampleRate*/, std::size_t framesPerBuffer)
{
    sampleIndex = 0;
    buffer.assign (framesPerBuffer, 0);
}

std::vector<Source *> TabPlay::children()
{
    return {};
}

} // namespace lst
