
#ifndef __LST__QuadChorus__
#define __LST__QuadChorus__

#include "Source.hpp"
#include "Mixer.h"
#include "Add.h"
#include "Constant.h"
#include "LookupOscillator.h"
#include "VariableDelayTap.h"
#include "MultiTapDelay.h"
#include <memory>
#include <list>
#include "ChorusTap.h"
#include "Chorus.h"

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
    const int numTaps = 4; //this is quad chorus

    std::vector<double> outputBuffer;
};

#endif
