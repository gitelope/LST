
#include "AllPass.h"
#include <cassert>
#include <iostream>

using std::cout;
using std::endl;

AllPass::AllPass(double delayTime, double gain, SharedSource & inputSignal)
:
gain(gain),
inputSignal(inputSignal),
combFilter(delayTime,gain,inputSignal)
{
    assert(inputSignal!=nullptr);
}

void AllPass::Render(long long time)
{
    //read in from input
    auto const & input = inputSignal->out();
    assert(buffer.size() == input.size());
    
    //read in from comb filter
    auto const & combOutput = combFilter.out();
    assert(buffer.size() == combOutput.size());
    
    //mix samples to buffer
    const double combGain = 1. - gain*gain;
    for(std::size_t i = 0; i<buffer.size(); i++)
    {
        //this could be replaced with two Gains and an Add. It would greatly simplify this whole method. I mostly did this because LST couldn't handle feedback.
        buffer.at(i) = combGain * combOutput.at(i) - gain * input.at(i);
    }
}

std::vector<double> AllPass::out() const
{
    return buffer;
}
void AllPass::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    buffer.resize(framesPerBuffer);
}
//std::vector<Source &> AllPass::children()
//{
//    return std::vector<Source &>{{*inputSignal,combFilter}};
//}
