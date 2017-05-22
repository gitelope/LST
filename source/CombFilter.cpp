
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

CombFilter::CombFilter(double delayTime, double gain, Source * inputSignal)
:
delay(delayTime),
feedbackGain(gain),
sampleRate(0)
{
    assert(inputSignal!=nullptr);

    delay.SetInput(&add);
    feedbackGain.SetInput(&delay);
    add.SetInputs(inputSignal, &feedbackGain);
}
void CombFilter::Render(long long time)
{
    output = delay.out();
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
    return {&delay};
}
