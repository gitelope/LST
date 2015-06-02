
#include "Delay.h"
#include <iostream>
#include <cassert>

Delay::Delay(double delayTime, int maxDelayInSamples,
             SharedSource & inputSignal)
:delayTime(delayTime),
table(maxDelayInSamples),
soundSource(inputSignal)
{
    assert(inputSignal!=nullptr);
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
void Delay::PrepareToPlay(double sampleRate,
                          std::size_t framesPerBuffer){
    SetSampleRate(sampleRate);
    buffer.resize(framesPerBuffer);
    ResetHistory();
    soundSource->PrepareToPlay(sampleRate, framesPerBuffer);
}
void Delay::ResetHistory(){
    table.Reset();
    
    writeLocation=0;
    readLocation = writeLocation - delayTime * sampleRate;
    if(readLocation<0){
        std::cout << "Delay::ResetHistory() reports table.length() = " << table.length() << std::endl;
        std::cout << "Delay::ResetHistory() reports old readLocation = " << readLocation << std::endl;
        readLocation += table.length();
        std::cout << "Delay::ResetHistory() reports new readLocation = " << readLocation << std::endl;
    }
    assert(readLocation>=0);
    
    alreadyVisited=false;
}
/*
void Delay::ResetHistory(){
    table.Reset();
    writeLocation=0;
    readLocation = writeLocation - delayTime * sampleRate;
    if(readLocation<0) readLocation += table.length();
    assert(readLocation>=0);
    alreadyVisited=false;
}
*/
void Delay::SetSampleRate(double newSampleRate){
    if(newSampleRate!=sampleRate){
        assert(newSampleRate!=0);
        sampleRate=newSampleRate;
        const long newDelayLineLengthInSamples = ceil(delayTime*sampleRate);
        table.Resize(newDelayLineLengthInSamples);
    }
}
/*
void Delay::SetSampleRate(double newSampleRate){
    if(newSampleRate!=sampleRate){
        const double delayLineLengthInSeconds = table.length()/sampleRate;
        sampleRate=newSampleRate;
        const long newDelayLineLengthInSamples = ceil(delayLineLengthInSeconds*sampleRate);
        table.Resize(newDelayLineLengthInSamples);
    }
}*/
