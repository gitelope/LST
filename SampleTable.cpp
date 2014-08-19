
#include <iostream>
#include "sndfile.h"
#include "SampleTable.h"

using std::cout;
using std::endl;

SampleTable::SampleTable(char const * const path){
    if(!InitializeWavetable(path)){
        cout << "Unable to read " << path << endl;
    }
}
SampleTable::SampleTable(std::string const & path){
    if(!InitializeWavetable(path.c_str())){
        cout << "Unable to read " << path << endl;
    }
}
SampleTable::SampleTable(std::vector<double> const & table, double sampleRate)
:mBuffer(table){
    mFrequency = sampleRate/length();
}

//performs linear interpolation
double SampleTable::amplitudeViaPhase(double phase) const{
    const int tableSize = static_cast<int>(mBuffer.size());
    const double sample = tableSize*phase;
    const double valueA = mBuffer.at(static_cast<int>(floor(sample)));
    const double valueB = mBuffer.at(static_cast<int>(ceil(sample))%tableSize);
    const double distance = sample-floor(sample);
    return linearInterpolation(valueA,valueB,distance);
}
//performs linear interpolation
double SampleTable::amplitudeViaSample(double sample) const{
    const double valueA = mBuffer.at(static_cast<int>(floor(sample)));
    const double valueB = mBuffer.at(static_cast<int>(ceil(sample))%mBuffer.size());
    const double distance = sample-floor(sample);
    return linearInterpolation(valueA,valueB,distance);
}
//performs no interpolation
double SampleTable::amplitudeViaSample(int sample) const{
    return mBuffer.at(sample);
}

int SampleTable::length() const{return mBuffer.size();}
double SampleTable::freq() const{return mFrequency;}

bool SampleTable::InitializeWavetable(char const * const filePath){
    SNDFILE * infile;
    SF_INFO sfinfo;
    
    //path is dir plus file name
    if (! (infile = sf_open (filePath, SFM_READ, &sfinfo))){
        printf ("Not able to open input file %s.\n", filePath);
        puts (sf_strerror (NULL)); //Print the error message from libsndfile
        return false;
    }
    cout << "\nSuccessful read of " << filePath << endl;
    cout << "channels: " << sfinfo.channels << endl;
    cout << "sample rate: " << sfinfo.samplerate << endl;
    cout << "format: " << sfinfo.format << endl;
    cout << "frames: " << sfinfo.frames << endl;
    long tableSize = sfinfo.frames;
    
    mFrequency = (double)sfinfo.samplerate / tableSize;
    mBuffer.resize(tableSize);
    double arrayIn[tableSize];
    
    //While there are.frames in the input file, read them.
    sf_read_double(infile, arrayIn, tableSize);
    CopyArrayToTable(arrayIn,tableSize);
    sf_close(infile);
    
    return true;
}
void SampleTable::CopyArrayToTable(double const * const array, int length){
    cout << "size of table: " << mBuffer.size() << endl;
    for(int i=0; i < length; i++){
        mBuffer[i]=array[i];
    }
}
double SampleTable::linearInterpolation(double a, double b, double distance) const{
    //distance is 0 to 1
    return a + (b-a)*distance;
}
