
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

    void SetMaximumDelayInSeconds(double seconds);
    std::string serialized();
    
private:
    
    double sampleRate;

    SharedMultiTapDelay multiTapDelay;
    SharedVariableDelayTap variableDelayTap;
    
    bool alreadyVisited, prepared;
    
    std::vector<double> outputBuffer;
};

#endif /* defined(__LST__ChorusTapV__) */

