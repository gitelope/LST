
#include "TabPlay.h"

TabPlay::TabPlay(std::size_t framesPerBuffer, std::shared_ptr<SampleTable> & table, bool repeat)
:wavetable(table),
sampleIndex(0),
buffer(framesPerBuffer),
repeat(repeat),
alreadyVisited(false)
{}

void TabPlay::ResetHistory(){
    sampleIndex=0;
    alreadyVisited=false;
}
void TabPlay::MovePlayHeadBackSamples(long samples){
    
    long temp = sampleIndex;
    temp -= samples;
    while(temp<0) temp += wavetable->length();
    
    sampleIndex=temp;
}
void TabPlay::ResetVisitedStatus(){ alreadyVisited = false; }

std::vector<double> const & TabPlay::out(){

    if(!alreadyVisited){
        for(auto & currentSample : buffer){
            if(sampleIndex >= wavetable->length()){
                if(repeat){
                    //wrap phase before retrieving samples
                    sampleIndex -= wavetable->length();
                    currentSample=wavetable->amplitudeViaSample(sampleIndex);
                    sampleIndex++;
                }
                else{
                    //return silence
                    currentSample=0;
                }
            }
            else{
                //retrieve samples
                currentSample=wavetable->amplitudeViaSample(sampleIndex);
                sampleIndex++;
            }
        }
        alreadyVisited = true;
    }
    return buffer;
}
void TabPlay::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
    buffer.resize(framesPerBuffer);
    alreadyVisited=false;
    //sampleIndex=0;
}