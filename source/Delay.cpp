
#include "Delay.h"
#include <iostream>
#include <cassert>

Delay::Delay(double delayTime, SharedSource & inputSignal)
:delayTime(delayTime),
sampleRate(0),
writeLocation(0),
readLocation(0),
soundSource(inputSignal),
alreadyVisited(false)
{
    assert(inputSignal!=nullptr);
}
std::vector<double> const & Delay::out(){
    if(!alreadyVisited){

        //read in from Source
        //store in table
        WriteSamples(soundSource->out());

        const double tapLengthInSamples = delayTime*sampleRate;

        //does this assertion make sense in this context. came from MTD::out()
        //assert(tapLengthInSamples <= table.length());

        double readLocation = writeLocation - tapLengthInSamples  - buffer.size();

        if(readLocation < 0) readLocation += table.length();

        assert(readLocation >= 0);
        assert(readLocation < table.length());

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
    //prevent overlap of read and write
    //imposes minimum size on delay based on block size
    assert(delayTime*sampleRate>buffer.size());
    //make sure delay line is big enough (assuming linear interpolation)
    table.Resize(ceil(delayTime*sampleRate+buffer.size()));
    ResetHistory();
    soundSource->PrepareToPlay(sampleRate, framesPerBuffer);
}
void Delay::ResetHistory(){
    writeLocation=0;
    //if(!tableEmpty){
        table.Reset();
        //tableEmpty=true;
    //}
    alreadyVisited=false;
}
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
