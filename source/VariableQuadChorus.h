
#ifndef __LST__VariableQuadChorus__
#define __LST__VariableQuadChorus__

#include "Source.hpp"
#include "Mixer.h"
#include "Add.h"
#include "Constant.h"
#include "LookupOscillator.h"
#include "VariableDelayTap.h"
#include "MultiTapDelay.h"
#include <memory>
#include <vector>
#include "ChorusTap.h"
#include "VariableChorus.h"
#include "Multiply.h"
#include "Cosine.hpp"
#include "Sine.hpp"

class VariableQuadChorus : public Source {

public:
    VariableQuadChorus(double lowestFrequency);
    
    //Source interface
    void Render(long long time) override;
    std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    //end Source
    
    void SetInput(Source * input);
    
    void SetMasterGain(Source * masterGain);
    void SetBaseDelay(Source * delay);
    void SetDepth(Source * depth);
    void SetRate(Source * frequency);
    void SetWetDryMix(Source * mix);
    //void Set(double gain, double delay, double depth, double frequency, double mix);
    
    //increases if necessary. doesn't shrink.
    void ReserveMaximumDelayInSeconds(double seconds);
    
    //void ResetHistory();
    
private:
    VariableChorus chorus; // the only child of this class
    const int numTaps = 4; //this is quad chorus

    std::deque<WritableTable> lookupTables;
    Constant zero, one;

    Constant piOverTwo;
    Multiply normalizedMix;
    Cosine dryGain;

    Sine sine;
    Constant multiplier;
    Multiply wetGain;

    std::vector<double> outputBuffer;
};

#endif
