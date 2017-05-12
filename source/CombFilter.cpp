
#include "CombFilter.h"
#include "Source.hpp"
#include "Delay.h"
#include "Gain.h"
#include "Add.h"
#include <cassert>
#include <iostream>
#include <memory>

using std::cout;
using std::endl;

CombFilter::CombFilter(double delayTime, double gain, SharedSource & inputSignal)
:
delay( std::make_shared<Delay>(delayTime) ),
feedbackGain( std::make_shared<Gain>(gain) ),
add( std::make_shared<Add>() ),
sampleRate(0)
{
    assert(inputSignal!=nullptr);
    
    //upcast to SharedSource
    auto baseAdd = SharedSource(add);
    auto baseDelay = SharedSource(delay);
    auto baseGain = SharedSource(feedbackGain);
    
    delay->SetInput(baseAdd);
    feedbackGain->SetInput(baseDelay);
    add->SetInputs(inputSignal,baseGain);
}
void CombFilter::Render(long long time)
{
    output = delay->out();
}
std::vector<double> CombFilter::out() const
{
    return output;
}
void CombFilter::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    this->sampleRate = sampleRate;
    output.resize(framesPerBuffer);
}
std::vector<Source *> CombFilter::children()
{
    return {delay.get(),feedbackGain.get(),add.get()};
}
