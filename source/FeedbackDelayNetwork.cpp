
#include "FeedbackDelayNetwork.h"
#include "Source.h"
#include <cassert>

FeedbackDelayNetwork::FeedbackDelayNetwork()
:alreadyVisited(false),
masterGain(1.),
sampleRate(0.)
{}
void FeedbackDelayNetwork::ResisterInput(SharedSource & input){
    assert( input != nullptr);
    soundSource = input;
}
void FeedbackDelayNetwork::ResetVisitedStatus(){
    if(alreadyVisited){
        soundSource->ResetVisitedStatus();
        outputMixer->ResetVisitedStatus();
        alreadyVisited=false;
    }
}
std::vector<double> const & FeedbackDelayNetwork::out(){
    if(!alreadyVisited){
        
        //read in from Source
        assert( soundSource != nullptr);
        auto const & input = soundSource->out();
        assert(input.size() == output.size());
        
        //assert(mix.size() == output.size());
        
        const double tapLengthInSamples = delayTime * sampleRate;
        
        double readLocation = writeLocation - tapLengthInSamples  - output.size();
        
        if(readLocation < 0) readLocation += table.size();
        
        assert(readLocation >= 0);
        assert(readLocation < table.size());
        
        //read delayed samples into output
        //feedback into delay along with input signal
        for(std::size_t i = 0; i<output.size(); i++){
            output.at(i) = table.amplitudeViaSample(readLocation);
            mix.at(i) = gain * output.at(i) + input.at(i);
            readLocation++;
            if(readLocation >= table.size()){
                readLocation -= table.size();
            }
        }
        //store in table
        WriteSamples(mix); //feedback
        alreadyVisited = true;
    }
    return output;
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
    output.resize(framesPerBuffer);
    mix.resize(framesPerBuffer);
    //prevent overlap of read and write
    //imposes minimum size on delay based on block size
    assert(delayTime*sampleRate>output.size());
    //make sure delay line is big enough (assuming linear interpolation)
    table.Resize(ceil(delayTime*sampleRate+output.size()));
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