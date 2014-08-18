
#include "SampleTable.h"

SampleTable::SampleTable(const char * path){
    //mFilePath = path;
    if(!InitializeWavetable(path)){
        cout << "Unable to read " << path << endl;
    }
}
SampleTable::SampleTable(const std::string & path){
    //mFilePath = path.c_str();
    if(!InitializeWavetable(path.c_str())){
        cout << "Unable to read " << path << endl;
    }
}
SampleTable::SampleTable(std::vector<double> const & table, double sampleRate)
:mBuffer(table){
    mFrequency = sampleRate/length();
}

//write sample to the buffer
void SampleTable::WriteAmplitude(int sample, double amplitude){
    mBuffer.WriteAmplitude(sample, amplitude);
}

double SampleTable::amplitudeViaPhase(double phase) const{
    return mBuffer.amplitudeViaPhase(phase);
}
double SampleTable::amplitudeViaSample(double sample) const{
    return mBuffer.amplitudeViaSample(sample);
}
double SampleTable::amplitudeViaSample(int sample) const{
    return mBuffer.amplitudeViaSample(sample);
}

int SampleTable::length() const{return mBuffer.length();}
double SampleTable::freq(){return mFrequency;}
void SampleTable::Resize(int tableSize){ mBuffer.Resize(tableSize); }

bool SampleTable::InitializeWavetable(const char * filePath){
    SNDFILE *infile;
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
    mBuffer.Resize(tableSize);
    double arrayIn[tableSize];
    
    //While there are.frames in the input file, read them.
    sf_read_double(infile, arrayIn, tableSize);
    mBuffer.WriteArrayToBufferVector(arrayIn,tableSize);
    sf_close(infile);
    
    return true;
}

