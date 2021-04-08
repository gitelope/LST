
#ifndef LST_ArrayWrapper_hpp
#define LST_ArrayWrapper_hpp

#include "Source.hpp"

//this exists for JUCE interoperability
//if not given an input array during the current tick,
//it will zero out the stale buffer before returning.

namespace lst
{

class ArrayWrapper : public Source
{
public:

    //Source
    void Render(long long time, size_t uniqueTaskID) override;
	std::vector<double> out() const override;
    void PrepareToPlay(double frameRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source
    
    void LoadArray(float const * source, std::size_t length);
    void LoadArray(double const * source, std::size_t length);
    
private:

    std::vector<double> outputBuffer;
};

} // namespace lst
    
#endif
