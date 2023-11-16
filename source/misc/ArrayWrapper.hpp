
#ifndef LST_ArrayWrapper_hpp
#define LST_ArrayWrapper_hpp

#include "../Source.hpp"
#include <cassert>

//this exists for JUCE interoperability
//if not given an input array during the current tick,
//it will zero out the stale buffer before returning.

namespace lst
{

class ArrayWrapper : public Source
{
public:

    //Source
    void Render (long long time, size_t samplesRequested) override;
	std::vector<double> out() const override;
    void PrepareToPlay (double frameRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source

    template <typename numericType>
    void LoadArray (numericType const * source, std::size_t length)
    {
        assert (length <= outputBuffer.size());
        for (size_t i = 0; i < length; ++i)
        {
            outputBuffer[i] = source[i];
        }
    }

private:

    std::vector<double> outputBuffer;
};

} // namespace lst
    
#endif
