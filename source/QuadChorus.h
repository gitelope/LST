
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

    QuadChorus(double lowestFrequency);

    //Source interface
    void Render(long long time) override;
    std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    //end Source

    void RegisterInput(Source * input);

    void SetMasterGain(double masterGain);
    void SetBaseDelay(double delay);
    void SetDepth(double depth);
    void SetRate(double frequency);
    void SetWetDryMix(double mix);
    //void Set(double gain, double delay, double depth, double frequency, double mix);
    void SetDelayLineLength(double seconds);
    
private:

    Chorus chorus;
    std::list<WritableTable> waveforms; // to avoid potential invalidatin of iterators
    const int numTaps = 4; //this is quad chorus

    std::vector<double> outputBuffer;
};

#endif
