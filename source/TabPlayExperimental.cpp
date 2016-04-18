
#include "TabPlayExperimental.hpp"
#include <cassert>
#include <cmath>

TabPlayExperimental::TabPlayExperimental(SharedSampleTable & table, bool repeat,
                                         double startTimeInSeconds, double endTimeInSeconds)
:wavetable(table),
sampleIndex(0),
repeat(repeat),
alreadyVisited(false),
startTimeInSeconds(startTimeInSeconds),
endTimeInSeconds(endTimeInSeconds),
sampleRate(0)
{}

void TabPlayExperimental::ResetHistory()
{
    sampleIndex = 0;
    alreadyVisited = false;
}

void TabPlayExperimental::ResetVisitedStatus()
{ alreadyVisited = false; }

std::vector<double> TabPlayExperimental::out( unsigned long long int timeInSamples )
{
    // lock guard ensures mutex is unlocked even if exception is thrown
    std::lock_guard<std::mutex> outLockGuard(outMutex);

    if(!alreadyVisited)
    {
        alreadyVisited = true;
        
        assert( sampleRate != 0 );
        const unsigned long long int startTimeInSamples = startTimeInSeconds * sampleRate;
        const unsigned long long int endTimeInSamples = endTimeInSeconds * sampleRate;
    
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
void TabPlayExperimental::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    this->sampleRate = sampleRate;
    alreadyVisited = false;
    buffer.resize(framesPerBuffer);
    //sampleIndex=0;
}

//void TabPlayExperimental::SetPhase(double phase){
//
//}
