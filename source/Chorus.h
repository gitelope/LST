
#ifndef __LST__Chorus__
#define __LST__Chorus__

#include "Source.h"
#include "Mixer.h"
#include "VariableDelayTap.h"
#include "MultiTapDelay.h"
#include <memory>

class Chorus : public Source{
public:
    std::vector<double> const & out() override;
    void ResetVisitedStatus() override;
private:
    std::shared_ptr<Mixer> mixer;
    std::shared_ptr<MultiTapDelay> multitapDelay;
    
};

#endif
