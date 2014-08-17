
#include "MultitapDelay.h"
#include <cassert>
//assert should only appear while debugging

MultitapDelay::MultitapDelay():mWritableBuffer(1){
    mWriteLocation=0;
    mSizeOfLastBufferReadIn=0;
}
void MultitapDelay::RegisterSoundSource(SoundSource & soundSource){
    mSoundSource = &soundSource;
    mVisited=false;
}

//this should be a double, no?
void MultitapDelay::ReportDelayTapInSamples(double samples){
    //makes mWritableBuffer larger if necessary to accomodate the reported tap length
    int roundedSamples = round(samples);
    if(roundedSamples > mWritableBuffer.length()) mWritableBuffer.Resize(roundedSamples);
}

std::vector<double> const & MultitapDelay::fillBuffer(double tapLengthInSamples, std::vector<double> & buffer){
    if(!mVisited){
        WriteInputToBuffer(mSoundSource->fillBuffer(buffer.size()));
        mSizeOfLastBufferReadIn = buffer.size();
        //note:  writeLocation is now at the end of the new buffer, not the beginning
        mVisited=true;
    }
    
    //return buffer to caller (DelayTap)
    //(make sure and use the right readLocation (not a buffer too late)
    
    double readLocation = mWriteLocation-mSizeOfLastBufferReadIn-tapLengthInSamples;
    
    if(readLocation<0){
        readLocation += (int)mWritableBuffer.length();
        assert(readLocation>0);
    }
    
    for(int i=0; i<buffer.size(); i++){
        buffer.at(i) = mWritableBuffer.amplitudeViaSample(readLocation);
        readLocation++;
        if(readLocation>=mWritableBuffer.length())readLocation -= mWritableBuffer.length();
    }
    
    return buffer;
}
void MultitapDelay::WriteInputToBuffer(std::vector<double> const & newSamples){
    for(int i=0; i < newSamples.size(); i++){
        mWritableBuffer.WriteAmplitude(mWriteLocation,newSamples.at(i));
        mWriteLocation++;
        if(mWriteLocation >= mWritableBuffer.length()){
            mWriteLocation -= mWritableBuffer.length();
        }
    }
}
void MultitapDelay::ResetVisitedStatus(){
    //std::cout << "MultitapDelay::ResetVisitedStatus() called." << std::endl;
    //std::cout << "mVisited: " << mVisited << std::endl;
    if(mVisited){
        mSoundSource->ResetVisitedStatus();
        mVisited=false;
    }
}

/*
std::vector<double> const & MultitapDelay::fillBufferOld(double tapLengthInSamples, std::vector<double> const & buffer){
    if(!mVisited){
        //read in from source
        double readLocation = mWriteLocation-tapLengthInSamples;
        
        WriteInputToBuffer(mSoundSource->fillBuffer(buffer.size()));
        
        
        if(readLocation<0){
            readLocation += (int)mWritableBuffer.length();
            assert(readLocation>0);
        }
        
        for(int i=0; i<buffer.size(); i++){
            buffer.at(i) = mWritableBuffer.amplitudeViaSample(readLocation);
            readLocation++;
            if(readLocation>=mWritableBuffer.length())readLocation -= mWritableBuffer.length();
        }
        mVisited=true;
    }
    return buffer;
}

*/