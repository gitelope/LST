
#include "MultiTapDelay.h"
#include <stdexcept>
#include <iostream>
#include <cmath>
#include <cassert>

static const bool debugMultiTapDelay = false;

MultiTapDelay::MultiTapDelay()
:mTable(1){
    mWriteLocation=0;
    mSizeOfLastBufferReadIn=0;
}
void MultiTapDelay::RegisterSoundSource(std::shared_ptr<SoundSource> & soundSource){
    mSoundSource = soundSource;
    alreadyVisited=false;
}
void MultiTapDelay::WriteInputToBuffer(std::vector<double> const & newSamples){
    if(debugMultiTapDelay){
        std::cout << "MultiTapDelay::WriteInputToBuffer()" << std::endl;
    }
    for(auto const & eachSample : newSamples){
        mTable.WriteSample(mWriteLocation,eachSample);
        
        mWriteLocation++;
        if(mWriteLocation >= static_cast<long>(mTable.length())){
            mWriteLocation -= mTable.length();
        }
    }
    if(debugMultiTapDelay){
        std::cout << "returning from MultiTapDelay::WriteInputToBuffer()" << std::endl;
    }
}
//this should be a double, no?
//could use a renaming. Why not "SetDelayTapInSamples"?
void MultiTapDelay::ReportDelayTapInSamples(double samples){
    //makes mTable larger if necessary to accomodate the reported tap length
    std::size_t roundedSamples = round(samples);
    if(roundedSamples > mTable.length()) mTable.Resize(roundedSamples);
}
void MultiTapDelay::MovePlayHeadBackSamples(long samples){
    long temp = mWriteLocation;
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

void MultiTapDelay::out(double tapLengthInSamples, std::vector<double> & buffer){
    if(debugMultiTapDelay) std::cout << "MultiTapDelay::out()" << std::endl;
    if(!alreadyVisited){
        WriteInputToBuffer(mSoundSource->out());
        mSizeOfLastBufferReadIn = buffer.size();
        //note:  writeLocation is now at the end of the new buffer, not the beginning
        alreadyVisited=true;
    }
    
    if(debugMultiTapDelay){
        std::cout << "MultiTapDelay::mWriteLocation: " << mWriteLocation << std::endl;
        std::cout << "MultiTapDelay::mSizeOfLastBufferReadIn: " << mSizeOfLastBufferReadIn << std::endl;
        std::cout << "tapLengthInSamples: " << tapLengthInSamples << std::endl;
    }
    
    //make sure and use the right readLocation (not a buffer too late)
    double readLocation = mWriteLocation-mSizeOfLastBufferReadIn-tapLengthInSamples;
    
    if(debugMultiTapDelay) std::cout << "readLocation before correction: " << readLocation << std::endl;
    
    if(readLocation<0){
        readLocation += mTable.length();
        assert(readLocation>0);
    }
    
    if(debugMultiTapDelay) std::cout << "readLocation after correction: " << readLocation << std::endl;
    
    for(auto & eachElement : buffer){
        eachElement = mTable.amplitudeViaSample(readLocation);
        readLocation++;
        //Important Note: you can actually ask the buffer
        //for a sample n-1+eps where eps is some number in (0,1 where n is it's length
        if(readLocation>=mTable.length())readLocation -= mTable.length();
    }
    if(debugMultiTapDelay) std::cout << "returning from MultiTapDelay::out()" << std::endl;
}
void MultiTapDelay::ResetVisitedStatus(){
    if(alreadyVisited){
        mSoundSource->ResetVisitedStatus();
        alreadyVisited=false;
    }
}
