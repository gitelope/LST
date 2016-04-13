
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
    std::vector<double> const & out(unsigned long long int time) override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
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
