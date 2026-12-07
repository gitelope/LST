// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_FeedbackDelayNetwork_hpp
#define LST_FeedbackDelayNetwork_hpp

#include <LST/Source.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <vector>

namespace lst
{

using FDN = class FeedbackDelayNetwork;

class FeedbackDelayNetwork : public Source
{
public:

    FeedbackDelayNetwork(Source & inputSignal, Buffer const & inputGains, Buffer const & delayTimes, std::vector<Buffer> const & feedbackMatrix, Buffer const & delayMixdownGains, double wetDryMix, double masterGain, InterpolationStrategy interpolationStrategy);

    // Source interface
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double frameRate, int framesPerBuffer) override;
    std::vector<Source *> const & children() override;
    // end Source

private:

    void ResetHistory();

    Source & inputSignal;
    Buffer inputGains;
    Buffer delayTimes;
    Buffer delayOutputs;
    std::vector<Buffer> feedbackMatrix;
    Buffer delayMixdownGains;
    double wetDryMix;
    double masterGain;
    Buffer output;

    double sampleRate;
    Buffer delayTimesInSamples; // set in PrepareToPlay
    std::vector<LookupTable> delayHistories; // init in P2P
    std::vector<int> writeLocations; // in samples

    std::vector<Source *> children_ {&inputSignal};
};

} // namespace lst

#endif
