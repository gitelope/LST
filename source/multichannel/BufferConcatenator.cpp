
#include "BufferConcatenator.hpp"
#include <cassert>

namespace lst
{

BufferConcatenator::BufferConcatenator (std::vector<Source *> && inputs)
:inputs {std::move (inputs)}
{}

void BufferConcatenator::Render (long long /*currentTimeInSamples*/, size_t samplesRequested)
{
    assert (samplesRequested <= output.size());
    size_t i = 0;
    for (auto input : inputs)
    {
        const auto inputBuffer = input->out();
        for (size_t j = 0; j < samplesRequested; ++j)
        {
            output [i++] = inputBuffer [j];
        }
        i += inputBuffer.size() - samplesRequested;
    }
    // Check that number of samples written is equal to the length of the output buffer.
    assert (i == output.size());
}

void BufferConcatenator::PrepareToPlay (double /*frameRate*/, std::size_t framesPerBuffer)
{
    output.resize (framesPerBuffer * inputs.size());
}

std::vector<double> BufferConcatenator::out() const
{
    return output;
}

std::vector<Source *> BufferConcatenator::children()
{
    return inputs;
}

void BufferConcatenator::AddInput (Source & newInput)
{
    inputs.emplace_back (&newInput);
}

} // namespace lst
