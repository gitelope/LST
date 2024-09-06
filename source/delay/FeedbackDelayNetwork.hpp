
#ifndef LST_FeedbackDelayNetwork_hpp
#define LST_FeedbackDelayNetwork_hpp

#include "../Source.hpp"
#include "../sampling/LookupTable.hpp"
#include <vector>

namespace lst
{

using FDN = class FeedbackDelayNetwork;

class FeedbackDelayNetwork : public Source
{
public:

    FeedbackDelayNetwork(Source & inputSignal, Buffer const & inputGains, Buffer const & delayTimes, std::vector<std::vector<double>> const & feedbackMatrix, Buffer const & delayMixdownGains, double wetDryMix, double masterGain, InterpolationStrategy interpolationStrategy);

    // Source interface
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double frameRate, int framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source

private:

    void ResetHistory();

    Source & inputSignal;
    Buffer inputGains;
    Buffer delayTimes;
    Buffer delayOutputs;
    std::vector<std::vector<double>> feedbackMatrix;
    Buffer delayMixdownGains;
    double wetDryMix;
    double masterGain;
    Buffer output;

    double sampleRate;
    std::vector<LookupTable> delayHistories; // init in P2P
    std::vector<int> writeLocations; // in samples
};

} // namespace lst

#endif
