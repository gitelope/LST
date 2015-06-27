
#include "CombFilter.h"
#include <cassert>
#include <iostream>

using std::cout;
using std::endl;

CombFilter::CombFilter(double delayTime, double gain, SharedSource & inputSignal)
:delayTime(delayTime),
gain(gain),
sampleRate(0),
alreadyVisited(false),
soundSource(inputSignal),
writeLocation(0)
{
    assert(inputSignal!=nullptr);
}

std::vector<double> const & CombFilter::out(){
    if(!alreadyVisited){
        
        //read in from Source
        auto const & input = soundSource->out();
        
        const double tapLengthInSamples = delayTime * sampleRate;
        
        //does this assertion make sense in this context. came from MTD::out()
        //assert(tapLengthInSamples <= table.size());
        
        double readLocation = writeLocation - tapLengthInSamples  - buffer.size();
        
        if(readLocation < 0) readLocation += table.size();
        
        assert(readLocation >= 0);
        assert(readLocation < table.size());
        
        //read samples from table
        //write samples to buffer
        assert(buffer.size() == input.size());
        for(std::size_t i = 0; i<buffer.size(); i++){
            buffer.at(i) = gain*table.amplitudeViaSample(readLocation) + input.at(i);
            readLocation++;
            if(readLocation >= table.size()){
                readLocation -= table.size();
            }
        }
        //store in table
        WriteSamples(buffer); //feedback
        alreadyVisited = true;
    }
    return buffer;
}
void CombFilter::WriteSamples(std::vector<double> const & newSamples){
    for(auto const & eachSample : newSamples){
        table.WriteSample(writeLocation,eachSample);
        writeLocation++;
        if(writeLocation >= table.size()){
            writeLocation -= table.size();
        }
    }
}
void CombFilter::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
    SetSampleRate(sampleRate);
    buffer.resize(framesPerBuffer);
    //prevent overlap of read and write
    //imposes minimum size on delay based on block size
    if(!(delayTime*sampleRate>buffer.size())){
        cout << delayTime*sampleRate << " " << buffer.size() << endl;
    }
    assert(delayTime*sampleRate>buffer.size());
    //make sure delay line is big enough (assuming linear interpolation)
    table.Resize(ceil(delayTime*sampleRate+buffer.size()));
    ResetHistory();
    soundSource->PrepareToPlay(sampleRate, framesPerBuffer);
}
void CombFilter::ResetVisitedStatus(){
    if(alreadyVisited){
        soundSource->ResetVisitedStatus();
        alreadyVisited=false;
    }
}
void CombFilter::ResetHistory(){
    writeLocation=0;
    table.Reset();
    alreadyVisited=false;
}
void CombFilter::SetSampleRate(double newSampleRate){
    if(newSampleRate!=sampleRate){
        assert(newSampleRate!=0);
        sampleRate=newSampleRate;
        const long newDelayLineLengthInSamples = ceil(delayTime*sampleRate);
        table.Resize(newDelayLineLengthInSamples);
    }
}