
#include "ExponentialInterpolator.hpp"
#include <cassert>
#include <cmath>

namespace lst
{

// Caution: make sure to scale every value coming in that needs scaling.

ExponentialInterpolator::ExponentialInterpolator (double startingValue,
                                                  double maximumPerSampleRatio,
                                                  double scale)
:nextValue (scale * startingValue)
,targetValue (scale * startingValue)
,maximumPerSampleRatio (maximumPerSampleRatio)
,scale (scale)
{
    assert (maximumPerSampleRatio > 1.);
}

void ExponentialInterpolator::SetTargetValue (double targetValue)
{
    this->targetValue = scale * targetValue;
}

void ExponentialInterpolator::Render (long long /*time*/, size_t samplesRequested)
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

std::vector<double> ExponentialInterpolator::out() const
{
    return buffer;
}

void ExponentialInterpolator::PrepareToPlay (double frameRate, std::size_t framesPerBuffer)
{
    buffer.resize (framesPerBuffer);
    assert (frameRate != 0);
}

std::vector<Source *> ExponentialInterpolator::children()
{
    return {};
}

} // namespace lst
