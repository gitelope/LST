
#include "TabPlay.h"

TabPlay::TabPlay(std::shared_ptr<SampleTable> & table, bool repeat)
:wavetable(table),
sampleIndex(0),
repeat(repeat),
alreadyVisited(false),
prepared(false)
{}

void TabPlay::ResetHistory(){
    sampleIndex=0;
    alreadyVisited=false;
}
void TabPlay::MovePlayHeadBackSamples(long samples){
    
    long temp = sampleIndex;
    temp -= samples;
    while(temp<0) temp += wavetable->size();
    
    sampleIndex=temp;
}
void TabPlay::ResetVisitedStatus(){ alreadyVisited = false; }

std::vector<double> const & TabPlay::out(){

    if(!alreadyVisited){
        alreadyVisited = true;
        prepared = false;
        for(auto & currentSample : buffer){
            if(sampleIndex >= wavetable->size()){
                if(repeat){
                    //wrap phase before retrieving samples
                    sampleIndex -= wavetable->size();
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
    }
    return buffer;
}
void TabPlay::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
    prepared = true;
    alreadyVisited = false;
    buffer.resize(framesPerBuffer);
    //sampleIndex=0;
}