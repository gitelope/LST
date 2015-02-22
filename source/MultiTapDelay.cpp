
#include "MultiTapDelay.h"
#include <stdexcept>
#include <iostream>
#include <cmath>
#include <cassert>

static const bool debugMultiTapDelay = false;

MultiTapDelay::MultiTapDelay()
:table(1){}
void MultiTapDelay::RegisterSource(std::shared_ptr<Source> & soundSource){
    mSource = soundSource;
    alreadyVisited=false;
}
void MultiTapDelay::WriteInputToBuffer(std::vector<double> const & newSamples){
    
    //std::cout << "WriteInputToBuffer reports table.length = " << table.length() << std::endl;
    
    if(debugMultiTapDelay){
        std::cout << "MultiTapDelay::WriteInputToBuffer()" << std::endl;
    }
    for(auto const & eachSample : newSamples){
        table.WriteSample(writeLocation,eachSample);
        
        writeLocation++;
        if(writeLocation >= static_cast<long>(table.length())){
            writeLocation -= table.length();
        }
    }
    if(debugMultiTapDelay){
        std::cout << "returning from MultiTapDelay::WriteInputToBuffer()" << std::endl;
    }
}
//this should be a double, no?
//could use a renaming. Why not "SetDelayTapInSamples"?
void MultiTapDelay::ReportDelayTapInSamples(double samples){
    //makes table larger if necessary to accomodate the reported tap length
    std::size_t roundedSamples = round(samples);
    if(roundedSamples > table.length()) table.Resize(roundedSamples);
}
void MultiTapDelay::MovePlayHeadBackSamples(long samples){
    long temp = writeLocation;
    temp -= samples;
    while(temp<0){
        temp += table.length();
    }
    writeLocation=temp;
}
void MultiTapDelay::Reset(){
    writeLocation=0;
    table.Reset();
}

void MultiTapDelay::out(std::shared_ptr<Source> const & tapTime, double sampleRate, std::vector<double> & buffer){
    
    if(debugMultiTapDelay) std::cout << "MultiTapDelay::out()" << std::endl;
    if(!alreadyVisited){
        WriteInputToBuffer(mSource->out());
        mSizeOfLastBufferReadIn = buffer.size();
        //note:  writeLocation is now at the end of the new buffer, not the beginning
        alreadyVisited=true;
    }
    
    if(debugMultiTapDelay){
        std::cout << "MultiTapDelay::writeLocation: " << writeLocation << std::endl;
        std::cout << "MultiTapDelay::mSizeOfLastBufferReadIn: " << mSizeOfLastBufferReadIn << std::endl;
        //std::cout << "tapLengthInSamples: " << tapLengthInSamples << std::endl;
    }
    
    const std::vector<double> tapTimes = tapTime->out();
    
    //make sure and use the right readLocation (not a buffer too late)
    
    assert(tapTimes.size()==buffer.size());
    
    for(size_t i=0; i<buffer.size(); i++){
        
        const double tapLengthInSamples = tapTimes.at(i)*sampleRate;
        if(tapLengthInSamples>=table.length()){
            std::cout << "tapLengthInSamples: " << tapLengthInSamples << std::endl;
        }
        assert(tapLengthInSamples < table.length());
        
        //std::cout << tapLengthInSamples << std::endl;
        double readLocation = i + writeLocation
        -mSizeOfLastBufferReadIn
        -tapLengthInSamples;
        
        const size_t tableLength = table.length();
        
        if(debugMultiTapDelay) std::cout << "readLocation before correction: " << readLocation << std::endl;
        
        if(readLocation < 0){
            std::cout << "readLocation before: " << readLocation << std::endl;
            readLocation += tableLength;
            std::cout << "readLocation after: " << readLocation << std::endl;
        }
        if(readLocation >= tableLength){
            readLocation -= tableLength;
        }
        assert(readLocation >= 0);
        
        if(readLocation >= tableLength){
            std::cout << std::endl;
            std::cout << "readLocation exceeds table length: " << readLocation << std::endl;
            std::cout << "writeLocation: " << writeLocation << std::endl;
            std::cout << "tapTimes.at("<<i<<"): " << tapTimes.at(i) << std::endl;
            std::cout << "sampleRate: " << sampleRate << std::endl;
            std::cout << "tap length in samples: " <<   tapLengthInSamples << std::endl;
            std::cout << "table length: " << tableLength << std::endl;
            std::cout << "size of last buffer read in: " << mSizeOfLastBufferReadIn << std::endl;
            std::cout << std::endl;
        }
        
        assert(readLocation < tableLength);
        
        if(debugMultiTapDelay) std::cout << "readLocation after correction: " << readLocation << std::endl;
        
        buffer.at(i) = table.amplitudeViaSample(readLocation);
    }

    if(debugMultiTapDelay) std::cout << "returning from MultiTapDelay::out()" << std::endl;
}

void MultiTapDelay::out(double tapLengthInSamples, std::vector<double> & buffer){
    if(debugMultiTapDelay) std::cout << "MultiTapDelay::out()" << std::endl;
    if(!alreadyVisited){
        WriteInputToBuffer(mSource->out());
        mSizeOfLastBufferReadIn = buffer.size();
        //note:  writeLocation is now at the end of the new buffer, not the beginning
        alreadyVisited=true;
    }
    
    if(debugMultiTapDelay){
        std::cout << "MultiTapDelay::writeLocation: " << writeLocation << std::endl;
        std::cout << "MultiTapDelay::mSizeOfLastBufferReadIn: " << mSizeOfLastBufferReadIn << std::endl;
        std::cout << "tapLengthInSamples: " << tapLengthInSamples << std::endl;
    }
    
    //make sure and use the right readLocation (not a buffer too late)
    double readLocation = writeLocation-mSizeOfLastBufferReadIn-tapLengthInSamples;
    
    if(debugMultiTapDelay) std::cout << "readLocation before correction: " << readLocation << std::endl;
    
    if(readLocation<0){
        readLocation += table.length();
        assert(readLocation>0);
    }
    
    if(debugMultiTapDelay) std::cout << "readLocation after correction: " << readLocation << std::endl;
    
    for(auto & eachElement : buffer){
        eachElement = table.amplitudeViaSample(readLocation);
        readLocation++;
        //Important Note: you can actually ask the buffer
        //for a sample n-1+eps where eps is some number in (0,1 where n is it's length
        if(readLocation>=table.length())readLocation -= table.length();
    }
    if(debugMultiTapDelay) std::cout << "returning from MultiTapDelay::out()" << std::endl;
}
void MultiTapDelay::ResetVisitedStatus(){
    if(alreadyVisited){
        mSource->ResetVisitedStatus();
        alreadyVisited=false;
    }
}
