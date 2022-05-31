
#include "LinearInterpolator.hpp"
#include <cassert>
#include <cmath>

namespace lst
{

LinearInterpolator::LinearInterpolator (double startingValue, double maximumChangeUnitsPerSecond, double scale)
:currentValue (scale * startingValue)
,targetValue (scale * startingValue)
,maximumChangeUnitsPerSecond (scale * maximumChangeUnitsPerSecond)
,scale (scale)
,frameRate (0)
,framesPerBuffer (0)
{}

void LinearInterpolator::SetTargetValue (double targetValue)
{
    this->targetValue = scale * targetValue;
}

void LinearInterpolator::Render (long long /*time*/)
{
    assert (buffer.size() > 0);
    
    // naively trying to make this threadsafe.
    // (targetValue may be changed by a GUI.)
    const double target = targetValue;
    
    assert (buffer.size()>0);
    
    if (buffer.front() == buffer.back() && buffer.back() == target && target == currentValue)
    {
        // no change. flat line last buffer as well as
        // this buffer so no need to compute new buffer.
    }
    else //compute buffer
    {
        assert(frameRate!=0);
        const double maximumChangeUnitsPerFrame
        = maximumChangeUnitsPerSecond/frameRate;
        
        for(size_t i = 0; i < buffer.size(); i++)
        {
            const double difference = target - currentValue;
            if(difference == 0)
            {
                buffer[i] = target;
            }
            else
            {
                if(std::abs(difference) > maximumChangeUnitsPerFrame)
                {
                    buffer[i] = currentValue;
                    const int sign = (difference > 0) - (difference < 0);
                    currentValue += sign * maximumChangeUnitsPerFrame;
                }
                else
                {
                    buffer[i] = targetValue;
                    currentValue = targetValue;
                }
            }
        }
    }
}

std::vector<double> LinearInterpolator::out() const
{
    return buffer;
}

void LinearInterpolator::PrepareToPlay(double frameRate, std::size_t framesPerBuffer)
{
    this->frameRate = frameRate;
    this->framesPerBuffer = framesPerBuffer;
    buffer.assign (this->framesPerBuffer, 0); // zero buffer
}

std::vector<Source *> LinearInterpolator::children()
{
    return {};
}

} // namespace lst
