
#include "TabPlay.h"

TabPlay::TabPlay(std::size_t framesPerBuffer, std::shared_ptr<SampleTable> & table, bool repeat)
:wavetable(table),
buffer(framesPerBuffer)
{
    mSampleIndex = 0;
    mRepeat = repeat;
    alreadyVisited = false;
}

void TabPlay::Reset(){
    mSampleIndex=0;
}
void TabPlay::MovePlayHeadBackSamples(long samples){
    
    long temp = mSampleIndex;
    temp -= samples;
    while(temp<0) temp += wavetable->length();
    
    mSampleIndex=temp;
}
void TabPlay::ResetVisitedStatus(){ alreadyVisited = false; }

std::vector<double> const & TabPlay::out(){

    if(!alreadyVisited){
        for(auto & currentSample : buffer){
            if(mSampleIndex >= wavetable->length()){
                if(mRepeat){
                    //wrap phase before retrieving samples
                    mSampleIndex -= wavetable->length();
                    currentSample=wavetable->amplitudeViaSample(mSampleIndex);
                    mSampleIndex++;
                }
                else{
                    //return silence
                    currentSample=0;
                }
            }
            else{
                //retrieve samples
                currentSample=wavetable->amplitudeViaSample(mSampleIndex);
                mSampleIndex++;
            }
        }
        alreadyVisited = true;
    }
    return buffer;
}
void TabPlay::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
    buffer.resize(framesPerBuffer);
}