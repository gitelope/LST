// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/misc/LinearInterpolator.hpp>
#include <cassert>
#include <cmath>

namespace lst
{

// Caution: make sure to scale every value coming in that needs scaling.

LinearInterpolator::LinearInterpolator (double startingValue,
                                        double maximumChangeUnitsPerSecond_,
                                        double scale_)
:scale (scale_)
,nextValue (scale * startingValue)
,targetValue (scale * startingValue)
,maximumChangeUnitsPerSecond (scale * maximumChangeUnitsPerSecond_)
{}

void LinearInterpolator::SetTargetValue (double targetValue_)
{
    targetValue = scale * targetValue_;
}

void LinearInterpolator::Render (long long /*time*/, int samplesRequested)
{
    assert (buffer.size() > 0);

    if (lastSamplesRequested > 0 &&
        buffer[0] == targetValue &&
        buffer[0] == buffer [lastSamplesRequested - 1] &&
        samplesRequested <= lastSamplesRequested)
    {
        // Nothing to do.
        // Every sample of last render is equal to the target
        // and we need no more samples than we did last time.
    }
    else // compute buffer
    {
        for (int i = 0; i < samplesRequested; ++i)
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

Buffer const & LinearInterpolator::out() const
{
    return buffer;
}

void LinearInterpolator::PrepareToPlay (double frameRate, int framesPerBuffer)
{
    buffer.resize (framesPerBuffer);
    lastSamplesRequested = 0;
    assert (frameRate != 0);
    maximumChangeUnitsPerSample = maximumChangeUnitsPerSecond / frameRate;
}

std::vector<Source *> const & LinearInterpolator::children()
{
    return children_;
}

} // namespace lst
