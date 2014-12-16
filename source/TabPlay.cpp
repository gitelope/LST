
#include "TabPlay.h"

TabPlay::TabPlay(int framesPerBuffer, std::shared_ptr<SampleTable> & table, bool repeat)
:wavetable(table),mBuffer(framesPerBuffer,0){
    mCurrentSample = 0;
    mRepeat = repeat;
    mVisited = false;
    mFramesPerBuffer = framesPerBuffer;
}

void TabPlay::Reset(){
    mCurrentSample=0;
}
void TabPlay::MovePlayHeadBackSamples(long samples){
    
    long temp = mCurrentSample;
    temp -= samples;
    while(temp<0) temp += wavetable->length();
    
    mCurrentSample=temp;
}
void TabPlay::ResetVisitedStatus(){ mVisited = false; }

std::vector<double> const & TabPlay::fillBuffer(size_t frames){
    //std::cout << "entering TabPlay::fillBuffer()" << std::endl;
    if(!mVisited){
        for(size_t i=0; i < frames; i++){
            if(mCurrentSample >= wavetable->length()){
                if(mRepeat){
                    //wrap phase before retrieving samples
                    mCurrentSample -= wavetable->length();
                    mBuffer.at(i)=wavetable->amplitudeViaSample(mCurrentSample);
                    mCurrentSample++;
                }
                else{
                    //return silence
                    mBuffer.at(i)=0;
                }
            }
            else{
                //retrieve samples
                mBuffer.at(i)=wavetable->amplitudeViaSample(mCurrentSample);
                mCurrentSample++;
            }
        }
        mVisited = true;
    }
    //std::cout << "leaving TabPlay::fillBuffer()" << std::endl;
    return mBuffer;
}
