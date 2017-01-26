
#include "TabPlayExperimental.hpp"
#include <cassert>
#include <cmath>

void TabPlayExperimental::ResetVisitedStatus(){}

TabPlayExperimental::TabPlayExperimental(SharedSampleTable & table, bool repeat, double startTimeInSeconds, double endTimeInSeconds)
:
wavetable(table),
sampleIndex(0),
currentTimeInSamples(-1),
repeat(repeat),
startTimeInSeconds(startTimeInSeconds),
endTimeInSeconds(endTimeInSeconds),
sampleRate(0)
{
    assert(table != nullptr);
}

void TabPlayExperimental::ResetHistory()
{
    currentTimeInSamples = -1;
    sampleIndex = 0;
}

std::vector<double> TabPlayExperimental::out( long long timeInSamples )
{
    // lock guard ensures mutex is unlocked even if exception is thrown
    std::lock_guard<std::mutex> outLockGuard(outMutex);

    if (timeInSamples > currentTimeInSamples)
    {
        currentTimeInSamples = timeInSamples;

        assert( sampleRate != 0 );
        const long long startTimeInSamples = startTimeInSeconds * sampleRate;
        const long long endTimeInSamples = endTimeInSeconds * sampleRate;
    
        for(auto & currentSample : buffer)
        {
            assert(wavetable != nullptr);

            // If play head reaches or passes end of table:
            if(sampleIndex >= wavetable->size())
            {
                if(repeat) // then wrap phase before retrieving samples.
                {
                    sampleIndex -= wavetable->size();
                }

                else // return silence.
                {
                    currentSample = 0;
                    ++timeInSamples;
                    continue;
                }
            }

            // t < start
            if( timeInSamples < startTimeInSamples )
            {
                currentSample = 0;
                ++timeInSamples;
            }
            // start <= t < end
            else if( timeInSamples < endTimeInSamples || endTimeInSeconds <= 0.)
            {
                // under these conditions only is phase advanced and
                // a non-zero signal produced.
                currentSample = wavetable->amplitudeViaSample(sampleIndex++);
                ++timeInSamples;
            }
            else // end <= t
            {
                currentSample = 0;
                ++timeInSamples;
            }

        }
    }
    return buffer;
}
void TabPlayExperimental::PrepareToPlay( double sampleRate, std::size_t framesPerBuffer )
{
    ResetHistory();
    this->sampleRate = sampleRate;
    buffer.resize(framesPerBuffer);
}

//void TabPlayExperimental::SetPhase(double phase){
//
//}
