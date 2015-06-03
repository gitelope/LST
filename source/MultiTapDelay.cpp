
#include "MultiTapDelay.h"
#include <stdexcept>
#include <iostream>
#include <cmath>
#include <cassert>

using std::cout;
using std::endl;

MultiTapDelay::MultiTapDelay()
:tableLengthInSeconds(0),
sampleRate(0),
writeLocation(0),
mSizeOfLastBufferReadIn(0),
alreadyVisited(false),
tableEmpty(true),
table(1) //do I need/want this?
{}

void MultiTapDelay::RegisterSource(SharedSource & soundSource){
    assert(soundSource!=nullptr);
    std::cout << "MTD: registering source" << std::endl;
    mSource = soundSource;
    std::cout << "MTD's mSource address: " << &mSource << std::endl;
    alreadyVisited=false;
}
void MultiTapDelay::WriteInputToBuffer(std::vector<double> const & newSamples){

    for(auto const & eachSample : newSamples){
        table.WriteSample(writeLocation,eachSample);
        
        writeLocation++;
        if(writeLocation >= static_cast<long>(table.length())){
            writeLocation -= table.length();
        }
    }
}

//deprecated?
void MultiTapDelay::ReportDelayTapInSamples(double samples){
    //makes table larger if necessary to accomodate the reported tap length
    assert(sampleRate!=0);
    
    //shouldn't this be ceil(), not round()?
    const std::size_t roundedSamples = round(samples);
    if(roundedSamples > table.length()){
        table.Resize(roundedSamples);
        tableLengthInSeconds=samples/sampleRate;
        std::cout << "void MultiTapDelay::ReportDelayTapInSamples(double samples):" << std::endl;
        std::cout << "tableLengthInSeconds set to " << tableLengthInSeconds << std::endl;
    }
}
void MultiTapDelay::ReportDelayTapInSeconds(double seconds){
    //assert(sampleRate!=0);
    //makes table larger if necessary to accomodate the reported tap length
    if(seconds>tableLengthInSeconds){
        tableLengthInSeconds=seconds;
        std::cout << "void MultiTapDelay::ReportDelayTapInSeconds(): " ;
        std::cout << "tableLengthInSeconds set to " << tableLengthInSeconds << std::endl;
        const std::size_t length = ceil(tableLengthInSeconds*sampleRate);
        if(length > table.length()) table.Resize(length);
    }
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
    if(!tableEmpty){
        table.Reset();
        tableEmpty=true;
    }
    alreadyVisited=false;
}
void MultiTapDelay::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
    AdjustTableSize(sampleRate);
    Reset();
    if(mSource!=nullptr){
    	mSource->PrepareToPlay(sampleRate, framesPerBuffer);
    }
}
void MultiTapDelay::AdjustTableSize(double newSampleRate){
    assert(tableLengthInSeconds!=0);
    if(newSampleRate != sampleRate){
        std::cout << "old sample rate: " << sampleRate << std::endl;
        std::cout << "new sample rate: " << newSampleRate << std::endl;
        std::cout << "table length in seconds: " << tableLengthInSeconds << std::endl;
        sampleRate = newSampleRate;
        const std::size_t length = ceil(tableLengthInSeconds*sampleRate);
        table.Resize(length);
    }
}
void MultiTapDelay::out(SharedSource const & tapTime, double sampleRate, std::vector<double> & buffer){
    assert(mSource!=nullptr);

    if(!alreadyVisited){
        WriteInputToBuffer(mSource->out());
        tableEmpty=false;
        mSizeOfLastBufferReadIn = buffer.size();
        //note:  writeLocation is now at the end of the new buffer, not the beginning
        alreadyVisited=true;
    }

    assert(tapTime!=nullptr);
    const std::vector<double> tapTimes = tapTime->out();
    
    //make sure and use the right readLocation (not a buffer too late)
    
    assert(tapTimes.size()==buffer.size());
    
    for(size_t i=0; i<buffer.size(); i++){
        
        const double tapLengthInSamples = tapTimes.at(i)*sampleRate;

        assert(tapLengthInSamples < table.length());

        double readLocation = writeLocation - tapLengthInSamples + i +  - mSizeOfLastBufferReadIn;

        if(readLocation < 0){
            readLocation += table.length();
        }
        if(readLocation >= table.length()){
            readLocation -= table.length();
        }
        assert(readLocation >= 0);
        assert(readLocation < table.length());

        buffer.at(i) = table.amplitudeViaSample(readLocation);
    }
}

void MultiTapDelay::out(double tapLengthInSamples, std::vector<double> & buffer){
    
    if(!alreadyVisited){
        WriteInputToBuffer(mSource->out());
        mSizeOfLastBufferReadIn = buffer.size();
        //note:  writeLocation is now at the end of the new buffer, not the beginning
        alreadyVisited=true;
    }
    
    //make sure and use the right readLocation (not a buffer too late)
    double readLocation = writeLocation-mSizeOfLastBufferReadIn-tapLengthInSamples;

    if(readLocation<0){
        readLocation += table.length();
        assert(readLocation>0);
    }
    
    for(auto & eachElement : buffer){
        eachElement = table.amplitudeViaSample(readLocation);
        readLocation++;
        //Important Note: you can actually ask the buffer
        //for a sample n-1+eps where eps is some number in [0,1) where n is it's length
        if(readLocation>=table.length())readLocation -= table.length();
    }
}
void MultiTapDelay::ResetVisitedStatus(){
    if(alreadyVisited){
        mSource->ResetVisitedStatus();
        alreadyVisited=false;
    }
}
