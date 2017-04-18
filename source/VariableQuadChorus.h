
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

using SharedVariableQuadChorus = std::shared_ptr<class VariableQuadChorus>;

// V is for variable parameters

class VariableQuadChorus : public Source {

public:
    VariableQuadChorus(double lowestFrequency);
    
    //Source interface
    void Render(long long time) override;
    std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //std::vector<Source &> children() override;
    //end Source
    
    void SetInput(SharedSource & input);
    
    void SetMasterGain(SharedSource & masterGain);
    void SetBaseDelay(SharedSource & delay);
    void SetDepth(SharedSource & depth);
    void SetRate(SharedSource & frequency);
    void SetWetDryMix(SharedSource & mix);
    //void Set(double gain, double delay, double depth, double frequency, double mix);
    
    //increases if necessary. doesn't shrink.
    void RequestDelayLineLength(double seconds);
    
    //void ResetHistory();
    
private:
    // VQC responsible for calling Render(), PrepareToPlay(), and out()
    // on member *instance* VC.
    VariableChorus chorus;
    const int numTaps = 4; //this is quad chorus

    std::vector<double> outputBuffer;
};

#endif
