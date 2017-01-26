
#include "TabPlay.h"
#include <cassert>
#include <cmath>

// a non-interpolating wavetable player (plays one sample per sample)
// speed dependent on sample rate

void TabPlay::ResetVisitedStatus(){}

TabPlay::TabPlay( SharedSampleTable & table, bool repeat )
:
wavetable(table),
sampleIndex(0),
currentTimeInSamples(-1),
repeat(repeat)
{}

void TabPlay::ResetHistory()
{
    sampleIndex = 0;
    currentTimeInSamples = -1;
}
//void TabPlay::SetPhase(double phase)
//{
//    
//}

std::vector<double> TabPlay::out( long long time )
{

    if( time > currentTimeInSamples )
    {
        currentTimeInSamples = time;
        for(auto & currentSample : buffer)
        {
            assert(wavetable != nullptr);
            if(sampleIndex >= wavetable->size())
            {
                if(repeat)
                {
                    //wrap phase before retrieving samples
                    sampleIndex -= wavetable->size();
                    currentSample=wavetable->amplitudeViaSample(sampleIndex);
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
                currentSample = wavetable->amplitudeViaSample( sampleIndex++ );
            }
        }
    }
    return buffer;
}
void TabPlay::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    // sampleRate not used.
    ResetHistory();
    buffer.resize(framesPerBuffer);
}