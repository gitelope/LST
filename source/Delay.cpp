
#include "Delay.h"
#include <iostream>

Delay::Delay(double delayTime, int maxDelayInSamples,
             std::size_t framesPerBuffer, double sampleRate,
             SharedSource & inputSignal)
:table(maxDelayInSamples),
buffer(framesPerBuffer,0)
{
    soundSource = inputSignal;
    writeLocation = 0;
    readLocation = writeLocation - delayTime * sampleRate;
    if(readLocation<0) readLocation += maxDelayInSamples;
    if(readLocation<0) std::cout << "warning: read pointer lags write pointer by more than a delay buffer" << std::endl;
    alreadyVisited=false;
}
std::vector<double> const & Delay::out(){
    if(!alreadyVisited){
        //read in from Source
        //store in table
        WriteSamples(soundSource->out());
        
        //read samples from table
        //write samples to buffer
        for(auto & eachSample : buffer){
            eachSample = table.amplitudeViaSample(readLocation);
            readLocation++;
            if(readLocation >= table.length()){
                readLocation -= table.length();
            }
        }
        alreadyVisited = true;
    }
    return buffer;
}
void Delay::ResetVisitedStatus(){
    if(alreadyVisited){
        soundSource->ResetVisitedStatus();
        alreadyVisited=false;
    }
}
void Delay::WriteSamples(std::vector<double> const & newSamples){
    for(auto const & eachSample : newSamples){
        table.WriteSample(writeLocation,eachSample);
        writeLocation++;
        if(writeLocation >= table.length()){
            writeLocation -= table.length();
        }
    }
}
void Delay::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
    //set sample rate
    //set frames per buffer
    //reset history
    //reset visited status
}
