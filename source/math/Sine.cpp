
#include "Sine.hpp"
#include <cassert>
#include <cmath>

namespace lst
{

Sine::Sine(Source & input)
:input(input)
{}

// Source interface
void Sine::Render(long long /*time*/, size_t /*uniqueTaskNumber*/)
{
    auto const & inputSignal = input.out();
    assert(buffer.size()>0);
    auto inputIterator = inputSignal.begin();
    for(auto & eachSample : buffer)
    {
        eachSample = sin(*inputIterator++); // replace with table lookup
    }
}
std::vector<double> Sine::out() const
{
    return buffer;
}
void Sine::PrepareToPlay(double /*sampleRate*/, std::size_t framesPerBuffer)
{
    buffer.resize(framesPerBuffer);
}
std::vector<Source *> Sine::children()
{
    return {&input};
}
// end Source

} // namespace lst

/*
 Sine::Sine(Source * input, size_t wavetableSize, InterpolationStrategy is)
 :input(input)
 ,wavetable(wavetableSize,is)
 {
 GenerateSineTable(wavetable);
 }
 
 // Source interface void Sine::Render(long long time, size_t uniqueTaskNumber)
 {
 auto const & inputSignal = input->out();
 assert(output.size()>0);
 auto inputIterator = inputSignal.begin();
 for(auto & eachSample : output)
 {
 double phase = *inputIterator++ / twoPi;
 while(phase < 0) ++phase;
 while(phase >= 1) --phase;
 eachSample = wavetable.amplitudeViaPhase(phase);
 }
 }
 std::vector<double> Sine::out() const
 {
 return output;
 }
 void Sine::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
 {
 output.resize(framesPerBuffer);
 }
 std::vector<Source *> Sine::children()
 {
 return {input};
 }
 // end Source
 
 //void SetInput(SharedSource & inputSignal);
*/
