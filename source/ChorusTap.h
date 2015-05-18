
#ifndef __LST__ChorusTap__
#define __LST__ChorusTap__

#include "Source.h"
#include <memory>
#include "LookupTable.h"
#include "LookupOscillator.h"
#include "MultiTapDelay.h"
#include "Constant.h"
#include "Sum.h"
#include "VariableDelayTap.h"
#include <cassert>

class ChorusTap : public Source{
public:
    ChorusTap(double baseDelay, double chorusDepth, double modulationFrequency,
              std::shared_ptr<LookupTable> & waveform, double sampleRate,
              std::size_t framesPerBuffer, std::shared_ptr<MultiTapDelay> & multitap);
    
    //Source interface
    std::vector<double> const & out() override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //end Source
    
    void Set(double delay, double depth, double frequency);
    void SetDelay(double delay);
    void SetDepth(double depth);
    void SetFrequency(double frequency);
    
private:
    double sampleRate;
    
    std::shared_ptr<MultiTapDelay> multiTapDelay;
    std::shared_ptr<LookupOscillator> modulator;
    std::shared_ptr<Constant> baseTapLengthInSeconds;
    std::shared_ptr<Sum> modulatedTapLengthInSeconds;
    
    std::shared_ptr<VariableDelayTap> variableDelayTap;
    
    bool alreadyVisited;
    
    std::vector<double> outputBuffer;
};

#endif /* defined(__LST__ChorusTap__) */
