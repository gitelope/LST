
#include "BufferConcatenator.hpp"

namespace lst
{

BufferConcatenator::BufferConcatenator (std::vector<Source *> && inputs)
:inputs {std::move (inputs)}
{}

void BufferConcatenator::Render (long long /*currentTimeInSamples*/)
{
    size_t i = 0;
    for (auto input : inputs)
    {
        const auto inputBuffer = input->out();
        for (auto const & sample : inputBuffer)
        {
            output [i++] = sample;
        }
    }
    // Check that number of samples written is equal to the length of the output buffer.
    assert (i == output.size());
}

void BufferConcatenator::PrepareToPlay (double /*frameRate*/, std::size_t framesPerBuffer)
{
    output.assign (framesPerBuffer * inputs.size(), 0);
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
