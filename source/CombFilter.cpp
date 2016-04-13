
#include "CombFilter.h"
#include "Source.h"
#include "Delay.h"
#include "Gain.h"
#include "Add.h"
#include <cassert>
#include <iostream>
#include <memory>

using std::cout;
using std::endl;

CombFilter::CombFilter(double delayTime, double gain, SharedSource & inputSignal)
:delay(std::make_shared<Delay>(delayTime)),
feedbackGain(std::make_shared<Gain>(gain)),
add(std::make_shared<Add>()),
alreadyVisited(false),
prepared(false),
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
std::vector<double> const & CombFilter::out( unsigned long long int time ){
    if(!alreadyVisited){
        alreadyVisited = true;
        prepared = false;
        output = delay->out(time);
    }
    return output;
}
void CombFilter::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
    if(!prepared || sampleRate != this->sampleRate || framesPerBuffer != output.size()){
        this->sampleRate = sampleRate;
        output.resize(framesPerBuffer);
        alreadyVisited=false;
        prepared = true;
        delay->PrepareToPlay(sampleRate, framesPerBuffer);
    }
}
void CombFilter::ResetVisitedStatus(){
    if(alreadyVisited){
        alreadyVisited=false;
        delay->ResetVisitedStatus();
    }
}