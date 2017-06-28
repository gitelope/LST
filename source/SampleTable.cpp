
#include <iostream>
#include <cassert>
#include "sndfile.h"
#include "SampleTable.h"

using std::cout;
using std::endl;

SampleTable::SampleTable(char const * const path)
{
    if(!InitializeWavetable(path))
    {
        cout << "Unable to read " << path << endl;
    }
}
SampleTable::SampleTable(std::string const & path)
{
    if(!InitializeWavetable(path.c_str()))
    {
        cout << "Unable to read " << path << endl;
    }
}
SampleTable::SampleTable(std::vector<double> const & table, double sampleRate)
:table(table)
{
    mFrequency = sampleRate/size();
}

// performs linear interpolation
double SampleTable::amplitudeViaPhase(double phase) const
{
    assert(table.size()!=0);
    return linearInterpolation(table.size()*phase, table);
}
double SampleTable::amplitudeViaPhaseReversePlayback(double phase) const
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
double SampleTable::amplitudeViaSample(double sample) const
{
    assert(table.size()!=0);
    return linearInterpolation(sample, table);
}

double SampleTable::amplitudeViaWholeNumberSample(std::size_t sample) const
{
    assert(table.size()!=0 && sample<table.size());
    return table[sample];
}

std::size_t SampleTable::size() const{return table.size();}
double SampleTable::freq() const{return mFrequency;}
void SampleTable::CopyArrayToTable(double const * const array, std::size_t length)
{
    assert(length <= table.size());
    for(std::size_t i=0; i < length; i++)
    {
        table[i]=array[i];
    }
}
double SampleTable::linearInterpolation(double sample, std::vector<double> const & table) const
{
    const std::size_t index1 = floor(sample);
    const std::size_t index2 = static_cast<std::size_t>(ceil(sample))%table.size();
    //const size_t index1 = static_cast<size_t>(floor(sample));
    
    const double a = table.at(index1);
    const double b = table.at(index2);
    const double delta_i = sample - index1;
    return a + (b-a) * delta_i;
}
bool SampleTable::InitializeWavetable(char const * const filePath)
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

    mFrequency = static_cast<double>(sfinfo.samplerate) / tableSize;
    table.resize(tableSize);
    double * inputArray = new double[tableSize];

    //While there are.frames in the input file, read them.
    sf_read_double(infile, inputArray, tableSize);
    CopyArrayToTable(inputArray,tableSize);
    sf_close(infile);

    delete [] inputArray;
    
    return true;
}
