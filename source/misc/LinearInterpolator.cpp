
#include "LinearInterpolator.hpp"
#include <cassert>
#include <cmath>

namespace lst
{

// Caution: make sure to scale every value coming in that needs scaling.

LinearInterpolator::LinearInterpolator (double startingValue,
                                        double maximumChangeUnitsPerSecond,
                                        double scale)
:nextValue (scale * startingValue)
,targetValue (scale * startingValue)
,maximumChangeUnitsPerSecond (scale * maximumChangeUnitsPerSecond)
,scale (scale)
{}

void LinearInterpolator::SetTargetValue (double targetValue)
{
    this->targetValue = scale * targetValue;
}

void LinearInterpolator::Render (long long /*time*/, size_t samplesRequested)
{
    assert (buffer.size() > 0);

    if (buffer.front() == targetValue &&
        buffer.front() == buffer [lastSamplesRequested - 1] &&
        samplesRequested <= lastSamplesRequested)
    {
        // Nothing to do.
        // Every sample of last render is equal to the target
        // and we need no more samples than we did last time.
    }
    else // compute buffer
    {
        for (size_t i = 0; i < samplesRequested; ++i)
        {
            buffer[i] = nextValue;

            // Compute new nextValue.
            const double difference = targetValue - nextValue;
            if (std::abs (difference) > maximumChangeUnitsPerSample)
            {
                const int sign = (difference > 0) - (difference < 0);
                nextValue += sign * maximumChangeUnitsPerSample;
            }
            else
            {
                nextValue = targetValue;
            }
        }
    }
    // nextValue's current value will be used
    // for the first sample of the next buffer
    // regardless of the target at that time.
    lastSamplesRequested = samplesRequested;
}

std::vector<double> LinearInterpolator::out() const
{
    return buffer;
}

void LinearInterpolator::PrepareToPlay (double frameRate, std::size_t framesPerBuffer)
{
    buffer.resize (framesPerBuffer);
    assert (frameRate != 0);
    maximumChangeUnitsPerSample = maximumChangeUnitsPerSecond / frameRate;
}

std::vector<Source *> LinearInterpolator::children()
{
    return {};
}

} // namespace lst
