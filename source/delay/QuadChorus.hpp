
#ifndef LST_QuadChorus_hpp
#define LST_QuadChorus_hpp

#include "Chorus.hpp"
#include <list>

namespace lst
{

class QuadChorus : public Source
{
public:

    QuadChorus(Source & input, double masterGain, double baseDelay, double depth, double frequency, double wetDryMix, size_t wavetableSize, InterpolationStrategy);

    // Source interface
    void Render (long long time, size_t samplesRequested) override;
    std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source

private:

    Chorus chorus;
    std::list<LookupTable> waveforms; // to avoid potential invalidation of iterators when adding new members

    std::vector<double> outputBuffer;
};

} // namespace lst

#endif
