
#include "TabPlay.hpp"
#include <cassert>
#include <cmath>

// a non-interpolating wavetable player (plays one sample per sample)
// speed dependent on sample rate

namespace lst
{

TabPlay::TabPlay( LookupTable & table, bool repeat )
:wavetable(table)
,sampleIndex(0)
,repeat(repeat)
{}

void TabPlay::ResetHistory()
{
    sampleIndex = 0;
}
//void TabPlay::SetPhase(double phase)
//{
//    
//}

void TabPlay::Render(long long /*time*/, size_t /*uniqueTaskNumber*/)
{
    for(auto & currentSample : buffer)
    {
        if(sampleIndex >= wavetable.size())
        {
            if(repeat)
            {
                //wrap phase before retrieving samples
                sampleIndex -= wavetable.size();
                currentSample=wavetable.amplitudeViaWholeNumberSample(sampleIndex);
                sampleIndex++;
            }
            else
            {
                currentSample = 0; //return silence
            }
        }
        else
        {
            // retrieve samples
            currentSample = wavetable.amplitudeViaWholeNumberSample( sampleIndex++ );
        }
    }
}

std::vector<double> TabPlay::out() const
{
    return buffer;
}
void TabPlay::PrepareToPlay(double /*sampleRate*/, std::size_t framesPerBuffer)
{
    // sampleRate not used.
    ResetHistory();
    buffer.resize(framesPerBuffer);
}

std::vector<Source *> TabPlay::children()
{
    return {};
}

} // namespace lst
