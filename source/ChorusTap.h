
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

using SharedChorusTap = std::shared_ptr<class ChorusTap>;

class ChorusTap : public Source{
public:
    ChorusTap(double baseDelay, double chorusDepth, double modulationFrequency,
              std::shared_ptr<LookupTable> & waveform, SharedMultiTapDelay & multitap);
    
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

    SharedMultiTapDelay multiTapDelay;
    std::shared_ptr<LookupOscillator> modulator;
    std::shared_ptr<Constant> baseTapLengthInSeconds;
    std::shared_ptr<Sum> modulatedTapLengthInSeconds;

    SharedVariableDelayTap variableDelayTap;

    bool alreadyVisited;
    bool prepared;

    std::vector<double> outputBuffer;
};

#endif /* defined(__LST__ChorusTap__) */
