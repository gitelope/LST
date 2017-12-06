
#ifndef __LST__QuadChorus__
#define __LST__QuadChorus__

#include "Source.hpp"
#include "Mixer.hpp"
#include "Add.hpp"
#include "Constant.hpp"
#include "LookupOscillator.hpp"
#include "VariableDelayTap.hpp"
#include "MultiTapDelay.hpp"
#include <memory>
#include <list>
#include "ChorusTap.hpp"
#include "Chorus.hpp"

class QuadChorus : public Source {
    
public:

    QuadChorus(Source & input, double masterGain, double baseDelay, double depth, double frequency, double mix, size_t wavetableSize, InterpolationStrategy);

    //Source interface
    void Render(long long time) override;
    std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    //end Source

private:

    Chorus chorus;
    std::list<LookupTable> waveforms; // to avoid potential invalidation of iterators when adding new members

    std::vector<double> outputBuffer;
};

#endif
