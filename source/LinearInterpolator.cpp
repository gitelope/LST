
#include "LinearInterpolator.h"
#include <cassert>
#include <cmath>

LinearInterpolator::LinearInterpolator(double startingValue, double maximumChangeUnitsPerSecond)
:alreadyVisited(false),
currentValue(startingValue),
targetValue(startingValue),
maximumChangeUnitsPerSecond(maximumChangeUnitsPerSecond),
frameRate(0),
framesPerBuffer(0)
{}

void LinearInterpolator::SetTargetValue(double targetValue){
    this->targetValue = targetValue;
}

std::vector<double> const & LinearInterpolator::out( unsigned long long int time ){
    assert(buffer.size()>0);

    //naively trying to make this threadsafe.
    //targetValue may be changed by the GUI.
    const double target = targetValue;
    
    if(!alreadyVisited){
        assert(buffer.size()>0);
        //perhaps this could be simplified:
        if(*buffer.begin() == *buffer.end()
           && *buffer.end() == target
           && target == currentValue){
            //do nothing
        }
        else{ //compute buffer

            const double maximumChangeUnitsPerFrame
            = maximumChangeUnitsPerSecond/frameRate;

            for(size_t i = 0; i < buffer.size(); i++){
                const double difference = target - currentValue;
                if(difference == 0){
                    buffer[i] = target;
                }
                else{
                    if(std::abs(difference) > maximumChangeUnitsPerFrame){
                        const int sign = (difference > 0) - (difference < 0);
                        currentValue += sign * maximumChangeUnitsPerFrame;
                        buffer[i] = currentValue;
                    }
                    else{
                        currentValue = targetValue;
                        buffer[i] = currentValue;
                    }
                }
            }
        }
    }
    return buffer;
}

void LinearInterpolator::ResetVisitedStatus(){
    alreadyVisited = false;
}
void LinearInterpolator::PrepareToPlay(double frameRate, std::size_t framesPerBuffer){
    this->frameRate = frameRate;
    this->framesPerBuffer = framesPerBuffer;
    buffer.assign(this->framesPerBuffer,0);
}