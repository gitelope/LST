
#include "LinearInterpolator.h"
#include <cassert>

LinearInterpolator::LinearInterpolator(double startingValue)
:alreadyVisited(false),
previousStartingValue(startingValue),
startingValue(startingValue),
endingValue(startingValue)
{}

void LinearInterpolator::SetTargetValue(double targetValue){
    endingValue = targetValue;
}

std::vector<double> const & LinearInterpolator::out(){
    assert(buffer.size()>0);

    if(!alreadyVisited){
        const double temp = endingValue;
        const double range = temp-startingValue;
        const double increment = range / buffer.size();
        
        if(*buffer.begin() == startingValue && *buffer.end() == temp-increment){
            // Do nothing when values did not change during the last buffer
            // and this buffer.
        }
        else{
            //compute ramp
            for(size_t i = 0; i < buffer.size(); i++){
                buffer[i] = startingValue + i * increment;
            }
            previousStartingValue = startingValue;
            startingValue = temp;
        }
    }

    return buffer;
}

void LinearInterpolator::ResetVisitedStatus(){
    alreadyVisited = false;
} //reset before computing next buffer
void LinearInterpolator::PrepareToPlay(double frameRate, std::size_t framesPerBuffer){
    buffer.assign(framesPerBuffer,0);
}