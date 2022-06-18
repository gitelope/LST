
#ifndef LST_DelayTap_hpp
#define LST_DelayTap_hpp

#include "MultiTapDelay.hpp"

/// A fixed delay tap to pull audio from a MultiTapDelay.

namespace lst
{

class DelayTap : public Source
{
public:

    DelayTap (MultiTapDelay & multitap, double tapTime);

    double tapTimeInSamples() const;

    //Source
    void Render (long long time, size_t samplesRequested) override;
    std::vector<double> out() const override;
    void PrepareToPlay (double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source

private:

    MultiTapDelay & multiTapDelay;
    std::vector<double> buffer;
    double tapTime;
    double tapTimeInSamples_ {0};
};

} // namespace lst

#endif
