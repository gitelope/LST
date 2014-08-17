
#include "TabPlay.h"

TabPlay::TabPlay(int framesPerBuffer, SampleTable * table, bool repeat)
:mBuffer(framesPerBuffer,0){
    wavetable = table;
    currentSample = 0;
    mRepeat = repeat;
    mVisited = false;
}

void TabPlay::ResetVisitedStatus(){ mVisited = false; }

std::vector<double> const & TabPlay::fillBuffer(int frames){
    //std::cout << "entering TabPlay::fillBuffer()" << std::endl;
    if(!mVisited){
        for(int i=0; i < frames; i++){
            if(currentSample >= wavetable->length()){
                if(mRepeat){
                    //wrap phase before retrieving samples
                    currentSample -= wavetable->length();
                    mBuffer.at(i)=wavetable->amplitudeViaSample(currentSample);
                    currentSample++;
                }
                else{
                    //return silence
                    mBuffer.at(i)=0;
                }
            }
            else{
                //retrieve samples
                mBuffer.at(i)=wavetable->amplitudeViaSample(currentSample);
                currentSample++;
            }
        }
        mVisited = true;
    }
    //std::cout << "leaving TabPlay::fillBuffer()" << std::endl;
    return mBuffer;
}