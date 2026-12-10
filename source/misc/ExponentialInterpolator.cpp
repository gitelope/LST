// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/misc/ExponentialInterpolator.hpp>
#include <cassert>
#include <cmath>

namespace lst
{

// Caution: make sure to scale every value coming in that needs scaling.

ExponentialInterpolator::ExponentialInterpolator (double startingValue,
                                                  double maximumPerSampleRatio_,
                                                  double scale_)
:scale (scale_)
,nextValue (scale * startingValue)
,targetValue (scale * startingValue)
,maximumPerSampleRatio (maximumPerSampleRatio_)
{
    assert (maximumPerSampleRatio > 1.);
}

void ExponentialInterpolator::SetTargetValue (double targetValue_)
{
    targetValue = scale * targetValue_;
}

void ExponentialInterpolator::Render (long long /*time*/, int samplesRequested)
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
            if (targetValue > nextValue && targetValue / nextValue > maximumPerSampleRatio)
            {
                nextValue *= maximumPerSampleRatio;
            }
            else if (targetValue < nextValue && nextValue / targetValue > maximumPerSampleRatio)
            {
                nextValue /= maximumPerSampleRatio;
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

Buffer const & ExponentialInterpolator::out() const
{
    return buffer;
}

void ExponentialInterpolator::PrepareToPlay ([[maybe_unused]] double frameRate, int framesPerBuffer)
{
    buffer.resize (framesPerBuffer);
    lastSamplesRequested = 0;
    assert (frameRate != 0);
}

std::vector<Source *> const & ExponentialInterpolator::children()
{
    return children_;
}

} // namespace lst
