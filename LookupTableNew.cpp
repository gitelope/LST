
#include <iostream>
#include <cassert>
#include "sndfile.h"
#include "LookupTableNew.hpp"

using std::cout;
using std::endl;

LookupTableNew::LookupTableNew()
:frequency(0),
sampleRate_(0)
{}

LookupTableNew::LookupTableNew(std::size_t size)
:frequency(0),
sampleRate_(0)
{
    table = std::vector<double>(size,0);
}

LookupTableNew::LookupTableNew(std::vector<double> const & samples)
:table(samples),
frequency(0),
sampleRate_(0)
{}

LookupTableNew::LookupTableNew(std::string const & path)
{
    if(!InitializeWavetable(path.c_str()))
    {
        cout << "Unable to read " << path << endl;
        assert(false);
    }
}
LookupTableNew::LookupTableNew(std::vector<double> const & table, double sampleRate)
:table(table)
{
    sampleRate_ = sampleRate;
    frequency = sampleRate_/size();
}
double LookupTableNew::freq() const { return frequency; }
double LookupTableNew::sampleRate() const{ return sampleRate_; }
// performs linear interpolation
double LookupTableNew::amplitudeViaPhase(double phase) const
{
    assert(table.size()!=0);
    return linearInterpolation(table.size()*phase, table);
}
double LookupTableNew::amplitudeViaPhaseReversePlayback(double phase) const
{
    // return the sample that ends here, i.e. starts one sample earlier.
    assert(table.size()!=0);
    double sampleIndex = table.size()*phase - 1.;
    if(sampleIndex < 0) sampleIndex += table.size();
    if(sampleIndex >= table.size()) sampleIndex -= table.size();
    assert(sampleIndex>=0 && sampleIndex<table.size());
    return linearInterpolation(sampleIndex, table);
}

// performs linear interpolation
double LookupTableNew::amplitudeViaSample(double sample) const
{
    assert(table.size()!=0);
    return linearInterpolation(sample, table);
}

double LookupTableNew::amplitudeViaWholeNumberSample(std::size_t sample) const
{
    assert(table.size()!=0 && sample<table.size());
    return table[sample];
}

std::size_t LookupTableNew::size() const{return table.size();}

void LookupTableNew::CopyArrayToTable(double const * const array, std::size_t length)
{
    assert(length <= table.size());
    for(std::size_t i=0; i < length; i++)
    {
        table[i]=array[i];
    }
}
double LookupTableNew::linearInterpolation(double sample, std::vector<double> const & table) const
{
    const std::size_t index1 = floor(sample);
    const std::size_t index2 = static_cast<std::size_t>(ceil(sample))%table.size();
    //const size_t index1 = static_cast<size_t>(floor(sample));
    
    const double a = table.at(index1);
    const double b = table.at(index2);
    const double delta_i = sample - index1;
    return a + (b-a) * delta_i;
}
bool LookupTableNew::InitializeWavetable(char const * const filePath)
{
    SNDFILE * infile;
    SF_INFO sfinfo;
    
    //path is dir plus file name
    if (! (infile = sf_open (filePath, SFM_READ, &sfinfo)))
    {
        printf ("Not able to open input file %s.\n", filePath);
        puts (sf_strerror (NULL)); //Print the error message from libsndfile
        exit(EXIT_FAILURE);
        return false;
    }
    else
    {
        //cout << "Successful read of " << filePath << endl;
        //cout << "channels: " << sfinfo.channels
        //<< ", sample rate: " << sfinfo.samplerate
        //<< ", format: " << sfinfo.format
        //<< ", frames: " << sfinfo.frames << endl;
    }
    
    const sf_count_t tableSize = sfinfo.frames;
    sampleRate_ = sfinfo.samplerate;
    frequency = sampleRate_ / tableSize;
    table.resize(tableSize);
    double * inputArray = new double[tableSize];
    
    //While there are.frames in the input file, read them.
    sf_read_double(infile, inputArray, tableSize);
    CopyArrayToTable(inputArray,tableSize);
    sf_close(infile);
    
    delete [] inputArray;
    
    return true;
}
void LookupTableNew::WriteSample(std::size_t index, double value)
{
    assert(table.size()!=0);
    table.at(index) = value;
}
void LookupTableNew::Resize(std::size_t tableSize)
{
    //std::cout << "\nLookupTableNew::Resize() called with tableSize = " << tableSize << std::endl;
    table.resize(tableSize,0);
    //std::cout << "new table size = " << table.size() << std::endl << std::endl;
}
void LookupTableNew::Reset()
{
    for(auto eachSample : table) eachSample = 0;
}

void GenerateWavetable(WaveShape shape, LookupTableNew & buffer)
{
    switch (shape)
    {
        case WaveShape::SINE:
            GenerateSineTable(buffer); break;
        case WaveShape::COSINE:
            GenerateCosineTable(buffer); break;
        case WaveShape::INVERTED_SINE:
            GenerateInvertedSineTable(buffer); break;
        case WaveShape::INVERTED_COSINE:
            GenerateInvertedCosineTable(buffer); break;
        default: break;
    }
}
void GenerateCosineTable(LookupTableNew & buffer)
{
    const double length = buffer.size();
    for(std::size_t frame=0; frame<length; frame++ )
    {
        const double phase = frame/length;
        buffer.WriteSample(frame, cos(2.*M_PI * phase));
    }
}
void GenerateInvertedCosineTable(LookupTableNew & buffer)
{
    const double length = buffer.size();
    for(std::size_t frame=0; frame<length; frame++ )
    {
        const double phase = frame/length;
        buffer.WriteSample(frame, -cos(2.*M_PI * phase));
    }
}
void GenerateSineTable(LookupTableNew & buffer)
{
    const double length = buffer.size();
    for(std::size_t frame=0; frame<length; frame++)
    {
        const double phase = frame/length;
        buffer.WriteSample(frame, sin(2.*M_PI * phase));
    }
}
void GenerateInvertedSineTable(LookupTableNew & buffer)
{
    const double length = buffer.size();
    for(std::size_t frame=0; frame<length; frame++)
    {
        const double phase = frame/length;
        buffer.WriteSample(frame, -sin(2.*M_PI * phase));
    }
}
