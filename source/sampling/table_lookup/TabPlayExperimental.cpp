
#include "TabPlayExperimental.hpp"
#include <cassert>
#include <cmath>

namespace lst
{

TabPlayExperimental::TabPlayExperimental (LookupTable & table, double gain, bool repeat, double startTimeInSeconds, double endTimeInSeconds)
:wavetable(table)
,sampleIndex(0)
,gain(gain)
,repeat(repeat)
,startTimeInSeconds(startTimeInSeconds)
,endTimeInSeconds(endTimeInSeconds)
,sampleRate(0)
{}

void TabPlayExperimental::ResetHistory()
{
    sampleIndex = 0;
}

void TabPlayExperimental::Render (long long time, size_t /*uniqueTaskNumber*/)
{
    // lock guard ensures mutex is unlocked even if exception is thrown
    //std::lock_guard<std::mutex> outLockGuard(outMutex);

    assert( sampleRate != 0 );
    const long long startTimeInSamples = round(startTimeInSeconds * sampleRate);
    const long long endTimeInSamples = round(endTimeInSeconds * sampleRate);
    
    for(auto & currentSample : buffer)
    {
        // If play head reaches or passes end of table:
        if(sampleIndex >= wavetable.size())
        {
            if(repeat) // then wrap phase before retrieving samples.
            {
                sampleIndex -= wavetable.size();
            }
            
            else // return silence.
            {
                currentSample = 0;
                ++time;
                continue;
            }
        }
        
        // t < start
        if( time < startTimeInSamples )
        {
            currentSample = 0;
            ++time;
        }
        // start <= t < end
        else if( time < endTimeInSamples || endTimeInSeconds <= 0.)
        {
            // under these conditions only is phase advanced and
            // a non-zero signal produced.
            currentSample = gain * wavetable.amplitudeViaWholeNumberSample(sampleIndex++);
            ++time;
        }
        else // end <= t
        {
            currentSample = 0;
            ++time;
        }
    }
}

std::vector<double> TabPlayExperimental::out() const
{
    return buffer;
}
void TabPlayExperimental::PrepareToPlay (double sampleRate, std::size_t framesPerBuffer)
{
    ResetHistory();
    this->sampleRate = sampleRate;
    buffer.resize(framesPerBuffer);
}

std::vector<Source *> TabPlayExperimental::children()
{
    return {};
}
//void TabPlayExperimental::SetPhase(double phase){
//
//}

} // namespace lst
