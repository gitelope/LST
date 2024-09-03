
#ifndef LST_MonoToStereo_hpp
#define LST_MonoToStereo_hpp

#include "../Source.hpp"

namespace lst
{

class MonoToStereo : public Source
{
public:

    MonoToStereo(Source & monoSource);

    // Source interface
    void Render (long long time, size_t samplesRequested) override;
    std::vector<double> out() const override; // interleaved stereo output
    void PrepareToPlay (double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source

private:

    Source & source;
    std::vector<double> interleavedStereoBuffer;
};

} // namespace lst

#endif
