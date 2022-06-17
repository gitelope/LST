
#ifndef BufferConcatenator_hpp
#define BufferConcatenator_hpp

#include "../Source.hpp"

namespace lst
{

class BufferConcatenator : public Source
{
public:

    BufferConcatenator (std::vector<Source *> && inputs);
    
    // Source interface
    void Render (long long currentTimeInSamples, size_t samplesRequested) override;
    void PrepareToPlay (double frameRate, std::size_t framesPerBuffer) override;
    std::vector<double> out() const override;
    std::vector<Source *> children() override;

    void AddInput (Source & newInput);

private:

    std::vector<Source *> inputs;

    // will be a concatenation of input buffers in the order inputs were added
    std::vector<double> output;
};

} // namespace lst

#endif
