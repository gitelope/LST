
#ifndef __LST__ChorusTapV__
#define __LST__ChorusTapV__

#include "Source.h"
#include <memory>
#include "LookupTable.h"
#include "LookupOscillatorV.h"
#include "MultiTapDelay.h"
#include "Constant.h"
#include "Add.h"
#include "VariableDelayTap.h"
#include <cassert>

using SharedChorusTapV = std::shared_ptr<class ChorusTapV>;

class ChorusTapV : public Source{
public:
    ChorusTapV(SharedSource & baseDelay, SharedSource & depth, SharedSource & modulationRate,
              SharedLookupTable & waveform, SharedMultiTapDelay & multitap);
    
    //Source interface
    std::vector<double> const & out() override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //end Source
    
    void Set(SharedSource & delay, SharedSource & depth, SharedSource & frequency);
    void SetDelay(SharedSource & delay);
    void SetDepth(SharedSource & depth);
    void SetFrequency(SharedSource & frequency);
    
    //double delay();
    //double depth();
    //double frequency();
    
    std::string serialized();
private:
    
    double sampleRate;
    
    SharedMultiTapDelay multiTapDelay;
    SharedLookupOscillatorV modulator;
    SharedSource baseTapLengthInSeconds;
    SharedAdd modulatedTapLengthInSeconds;
    
    SharedVariableDelayTap variableDelayTap;
    
    bool alreadyVisited;
    bool prepared;
    
    std::vector<double> outputBuffer;
};

#endif /* defined(__LST__ChorusTapV__) */
