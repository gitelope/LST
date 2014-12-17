
#include "TabPlay.h"

TabPlay::TabPlay(std::size_t framesPerBuffer, std::shared_ptr<SampleTable> & table, bool repeat)
:wavetable(table),
mBuffer(framesPerBuffer)
{
    mSampleIndex = 0;
    mRepeat = repeat;
    mVisited = false;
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
void TabPlay::ResetVisitedStatus(){ mVisited = false; }

std::vector<double> const & TabPlay::out(){
    //std::cout << "entering TabPlay::out())" << std::endl;
    if(!mVisited){
        for(auto & currentSample : mBuffer){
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
        mVisited = true;
    }
    //std::cout << "leaving TabPlay::out())" << std::endl;
    return mBuffer;
}
