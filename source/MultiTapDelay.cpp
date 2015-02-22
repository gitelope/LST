
#include "MultiTapDelay.h"
#include <stdexcept>
#include <iostream>
#include <cmath>
#include <cassert>

static const bool debugMultiTapDelay = false;

using std::cout;
using std::endl;

MultiTapDelay::MultiTapDelay()
:table(1){}
void MultiTapDelay::RegisterSource(SharedSource & soundSource){
    mSource = soundSource;
    alreadyVisited=false;
}
void MultiTapDelay::WriteInputToBuffer(std::vector<double> const & newSamples){
    
    //cout << "WriteInputToBuffer reports table.length = " << table.length() << endl;
    
    if(debugMultiTapDelay){
        cout << "MultiTapDelay::WriteInputToBuffer()" << endl;
    }
    for(auto const & eachSample : newSamples){
        table.WriteSample(writeLocation,eachSample);
        
        writeLocation++;
        if(writeLocation >= static_cast<long>(table.length())){
            writeLocation -= table.length();
        }
    }
    if(debugMultiTapDelay){
        cout << "returning from MultiTapDelay::WriteInputToBuffer()" << endl;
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

void MultiTapDelay::out(SharedSource const & tapTime, double sampleRate, std::vector<double> & buffer){
    
    if(debugMultiTapDelay) cout << "MultiTapDelay::out()" << endl;
    if(!alreadyVisited){
        WriteInputToBuffer(mSource->out());
        mSizeOfLastBufferReadIn = buffer.size();
        //note:  writeLocation is now at the end of the new buffer, not the beginning
        alreadyVisited=true;
    }
    
    if(debugMultiTapDelay){
        cout << "MultiTapDelay::writeLocation: " << writeLocation << endl;
        cout << "MultiTapDelay::mSizeOfLastBufferReadIn: " << mSizeOfLastBufferReadIn << endl;
        //cout << "tapLengthInSamples: " << tapLengthInSamples << endl;
    }
    
    const std::vector<double> tapTimes = tapTime->out();
    
    //make sure and use the right readLocation (not a buffer too late)
    
    assert(tapTimes.size()==buffer.size());
    
    cout << endl;
    for(size_t i=0; i<buffer.size(); i++){
        
        const double tapLengthInSamples = tapTimes.at(i)*sampleRate;
        if(tapLengthInSamples>=table.length()){
            cout << "tapLengthInSamples: " << tapLengthInSamples << endl;
        }
        assert(tapLengthInSamples < table.length());
        
        
        double readLocation = writeLocation - tapLengthInSamples + i +  - mSizeOfLastBufferReadIn;

        
        if(readLocation>=table.length()){
            cout << "Given: " << endl;
            cout << "i = " << i << endl;
            cout << "writeLocation = " << writeLocation << endl;
            cout << "mSizeOfLastBufferReadIn = " << mSizeOfLastBufferReadIn << endl;
            cout << "tapLengthInSamples = " << tapLengthInSamples << endl;
            cout << endl;
            cout << "i + writeLocation = " << i + writeLocation << endl;
            cout << "i + writeLocation - mSizeOfLastBufferReadIn = " << i + writeLocation - mSizeOfLastBufferReadIn << endl;
            cout << "i + writeLocation - mSizeOfLastBufferReadIn - tapLengthInSamples = " << i + writeLocation - mSizeOfLastBufferReadIn << endl;
            cout << endl;
            
            //cout << "readLocation just calculated = " << readLocation << endl << endl;
        }
        
        //const size_t tableLength = table.length();
        
        //if(debugMultiTapDelay) cout << "readLocation before correction: " << readLocation << endl;
        
        if(readLocation < 0){
            //cout << "readLocation before adding table length (" << tableLength << "): " << readLocation << endl;
            readLocation += table.length();
            //cout << "readLocation after: " << readLocation << endl;
        }
        if(readLocation >= table.length()){
            //cout << "readLocation before subtracting table length (" << tableLength << "): " << readLocation << endl;
            readLocation -= table.length();
            //cout << "readLocation after: " << readLocation << endl;
        }
        assert(readLocation >= 0);
        
        /*
        if(readLocation >= table.length()){
            cout << endl;
            cout << "readLocation exceeds table length: " << readLocation << endl;
            cout << "writeLocation: " << writeLocation << endl;
            cout << "tapTimes.at("<<i<<"): " << tapTimes.at(i) << endl;
            cout << "sampleRate: " << sampleRate << endl;
            cout << "tap length in samples: " <<   tapLengthInSamples << endl;
            cout << "table length: " << tableLength << endl;
            cout << "size of last buffer read in: " << mSizeOfLastBufferReadIn << endl;
            cout << endl;
        }
         */
        
        assert(readLocation < table.length());
        
        if(debugMultiTapDelay) cout << "readLocation after correction: " << readLocation << endl;
        
        buffer.at(i) = table.amplitudeViaSample(readLocation);
    }

    if(debugMultiTapDelay) cout << "returning from MultiTapDelay::out()" << endl;
}

void MultiTapDelay::out(double tapLengthInSamples, std::vector<double> & buffer){
    if(debugMultiTapDelay) cout << "MultiTapDelay::out()" << endl;
    if(!alreadyVisited){
        WriteInputToBuffer(mSource->out());
        mSizeOfLastBufferReadIn = buffer.size();
        //note:  writeLocation is now at the end of the new buffer, not the beginning
        alreadyVisited=true;
    }
    
    if(debugMultiTapDelay){
        cout << "MultiTapDelay::writeLocation: " << writeLocation << endl;
        cout << "MultiTapDelay::mSizeOfLastBufferReadIn: " << mSizeOfLastBufferReadIn << endl;
        cout << "tapLengthInSamples: " << tapLengthInSamples << endl;
    }
    
    //make sure and use the right readLocation (not a buffer too late)
    double readLocation = writeLocation-mSizeOfLastBufferReadIn-tapLengthInSamples;
    
    if(debugMultiTapDelay) cout << "readLocation before correction: " << readLocation << endl;
    
    if(readLocation<0){
        readLocation += table.length();
        assert(readLocation>0);
    }
    
    if(debugMultiTapDelay) cout << "readLocation after correction: " << readLocation << endl;
    
    for(auto & eachElement : buffer){
        eachElement = table.amplitudeViaSample(readLocation);
        readLocation++;
        //Important Note: you can actually ask the buffer
        //for a sample n-1+eps where eps is some number in (0,1 where n is it's length
        if(readLocation>=table.length())readLocation -= table.length();
    }
    if(debugMultiTapDelay) cout << "returning from MultiTapDelay::out()" << endl;
}
void MultiTapDelay::ResetVisitedStatus(){
    if(alreadyVisited){
        mSource->ResetVisitedStatus();
        alreadyVisited=false;
    }
}
