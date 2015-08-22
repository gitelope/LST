
#ifndef __LST__VariableQuadChorus__
#define __LST__VariableQuadChorus__

#include "Source.h"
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

class VariableQuadChorus : public Source{
public:
    VariableQuadChorus(double lowestFrequency);
    
    //Source interface
    std::vector<double> const & out() override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //end Source
    
    void RegisterInput(SharedSource & input);
    
    void RegisterMasterGain(SharedSource & masterGain);
    void RegisterBaseDelay(SharedSource & delay);
    void RegisterDepth(SharedSource & depth);
    void RegisterRate(SharedSource & frequency);
    void RegisterWetDryMix(SharedSource & mix);
    //void Set(double gain, double delay, double depth, double frequency, double mix);
    void SetDelayLineLength(double seconds);
    
    void ResetHistory();
    
private:
    SharedVariableChorus chorus;
    const int numTaps = 4; //this is quad chorus
    
    bool alreadyVisited;
    bool prepared;
    double sampleRate;
    
    std::vector<double> outputBuffer;
};

#endif
