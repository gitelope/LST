
#ifndef __LST__ArrayWrapper__
#define __LST__ArrayWrapper__

#include "Source.hpp"
#include <vector>

//this exists for JUCE interoperability
//if not given an input array during the current tick,
//it will zero out the stale buffer before returning.

using SharedArrayWrapper = std::shared_ptr<class ArrayWrapper>;

class ArrayWrapper : public Source {

public:

    //Source
    void Render(long long time) override;
	std::vector<double> out() const override;
    void PrepareToPlay(double frameRate, std::size_t framesPerBuffer) override;
    //std::vector<Source &> children() override;
    //end Source
    
    void LoadArray(float const * source, std::size_t length);
    
private:

    std::vector<double> outputBuffer;
};

#endif
