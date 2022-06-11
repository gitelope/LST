
#include "LinearInterpolator.hpp"
#include <cassert>
#include <cmath>

namespace lst
{

// Caution: make sure to scale every value coming in that needs scaling.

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

    if (buffer.front() == buffer.back() && buffer.back() == targetValue && targetValue == currentValue)
    {
        // no change. flat line last buffer as well as
        // this buffer so no need to compute new buffer.
    }
    else //compute buffer
    {
        for (auto & sample : buffer)
        {
            sample = currentValue;

            const double difference = targetValue - currentValue;
            if (std::abs (difference) > maximumChangeUnitsPerFrame)
            {
                const int sign = (difference > 0) - (difference < 0);
                currentValue += sign * maximumChangeUnitsPerFrame;
            }
            else
            {
                currentValue = targetValue;
            }
        }
    }
}

std::vector<double> LinearInterpolator::out() const
{
    return buffer;
}

void LinearInterpolator::PrepareToPlay (double frameRate, std::size_t framesPerBuffer)
{
    this->frameRate = frameRate;
    this->framesPerBuffer = framesPerBuffer;

    buffer.resize (framesPerBuffer);
    buffer.assign (buffer.size(), 0); // zero buffer

    assert (frameRate!=0);
    maximumChangeUnitsPerFrame = maximumChangeUnitsPerSecond / frameRate;
}

std::vector<Source *> LinearInterpolator::children()
{
    return {};
}

} // namespace lst
