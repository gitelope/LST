
#include "MultiTapDelay.h"
#include <stdexcept>
#include <iostream>
#include <cmath>
#include <cassert>

MultiTapDelay::MultiTapDelay()
:mTable(1){
    mWriteLocation=0;
    mSizeOfLastBufferReadIn=0;
}
void MultiTapDelay::RegisterSoundSource(std::shared_ptr<SoundSource> & soundSource){
    mSoundSource = soundSource;
    mVisited=false;
}
void MultiTapDelay::WriteInputToBuffer(std::vector<double> const & newSamples){
    for(size_t i=0; i < newSamples.size(); i++){
        mTable.WriteSample(mWriteLocation,newSamples[i]);
        mWriteLocation++;
        if(mWriteLocation >= mTable.length()){
            mWriteLocation -= mTable.length();
        }
    }
}
//this should be a double, no?
//could use a renaming. Why not "SetDelayTapInSamples"?
void MultiTapDelay::ReportDelayTapInSamples(double samples){
    //makes mTable larger if necessary to accomodate the reported tap length
    size_t roundedSamples = round(samples);
    if(roundedSamples > mTable.length()) mTable.Resize(roundedSamples);
}
void MultiTapDelay::MovePlayHeadBackSamples(long samples){
    int temp = mWriteLocation;
    temp -= samples;
    while(temp<0){
        temp += mTable.length();
    }
    mWriteLocation=temp;
}
void MultiTapDelay::Reset(){
    mWriteLocation=0;
    mTable.Reset();
}

void MultiTapDelay::fillBuffer(double tapLengthInSamples, std::vector<double> & buffer){
    
    if(!mVisited){
        WriteInputToBuffer(mSoundSource->fillBuffer(static_cast<int>(buffer.size())));
        mSizeOfLastBufferReadIn = static_cast<int>(buffer.size());
        //note:  writeLocation is now at the end of the new buffer, not the beginning
        mVisited=true;
    }
    
    //make sure and use the right readLocation (not a buffer too late)
    double readLocation = mWriteLocation-mSizeOfLastBufferReadIn-tapLengthInSamples;
    
    if(readLocation<0){
        readLocation += (int)mTable.length();
        assert(readLocation>0);
    }
    
    for(auto & eachElement : buffer){
        eachElement = mTable.amplitudeViaSample(readLocation);
        readLocation++;
        //Important Note: you can actually ask the buffer
        //for a sample n-1+eps where eps is some number in (0,1 where n is it's length
        if(readLocation>=mTable.length())readLocation -= mTable.length();
    }
}
void MultiTapDelay::ResetVisitedStatus(){
    if(mVisited){
        mSoundSource->ResetVisitedStatus();
        mVisited=false;
    }
}
