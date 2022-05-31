
#include <string>
#include <cassert>
#include "sndfile.h"
#include "LookupTable.hpp"
#include <cmath>

namespace lst
{

LookupTable::LookupTable(InterpolationStrategy is)
:frequency(0)
,sampleRate_(0)
{
    SetInterpolationStrategy(is);
}

LookupTable::LookupTable(std::size_t size, InterpolationStrategy is)
:table(size,0)
,frequency(0)
,sampleRate_(0)
{
    SetInterpolationStrategy(is);
}

LookupTable::LookupTable(std::vector<double> const & samples, InterpolationStrategy is)
:table(samples),
frequency(0),
sampleRate_(0)
{
    SetInterpolationStrategy(is);
}

LookupTable::LookupTable(std::string const & path, InterpolationStrategy is)
{
    InitializeWavetable(path.c_str());
    SetInterpolationStrategy(is);
}
LookupTable::LookupTable(std::vector<double> const & table, double sampleRate, InterpolationStrategy is)
:table(table)
{
    sampleRate_ = sampleRate;
    frequency = sampleRate_/size();
    SetInterpolationStrategy(is);
}

void LookupTable::SetInterpolationStrategy(InterpolationStrategy is)
{
    if(is==InterpolationStrategy::linear)
        lookup = &linearInterpolation;
    else if(is==InterpolationStrategy::hermite)
        lookup = &hermiteInterpolation;
    else throw std::invalid_argument("This type of interpolation not supported yet.");
}

double LookupTable::freq() const { return frequency; }
double LookupTable::sampleRate() const{ return sampleRate_; }
// performs linear interpolation
double LookupTable::amplitudeViaPhase(double phase) const
{
    assert(table.size()!=0);
    return lookup(table.size()*phase, table);
}
double LookupTable::amplitudeViaPhaseReversePlayback(double phase) const
{
    // return the sample that ends here, i.e. starts one sample earlier.
    assert(table.size()!=0);
    double sampleIndex = table.size()*phase - 1.;
    if(sampleIndex < 0) sampleIndex += table.size();
    if(sampleIndex >= table.size()) sampleIndex -= table.size();
    assert(sampleIndex>=0 && sampleIndex<table.size());
    return lookup(sampleIndex, table);
}

// performs linear interpolation
double LookupTable::amplitudeViaSample(double sample) const
{
    assert(table.size()!=0);
    return lookup(sample, table);
}

double LookupTable::amplitudeViaWholeNumberSample(std::size_t sample) const
{
    assert(table.size()!=0 && sample<table.size());
    return table[sample];
}

std::size_t LookupTable::size() const{return table.size();}

void LookupTable::CopyArrayToTable(double const * const array, std::size_t length)
{
    assert(length <= table.size());
    for(std::size_t i=0; i < length; i++)
    {
        table[i]=array[i];
    }
}

bool LookupTable::InitializeWavetable(std::string const & filePath)
{
    SNDFILE * infile;
    SF_INFO sfinfo;
    
    // path is dir plus file name
    if (! (infile = sf_open (filePath.c_str(), SFM_READ, &sfinfo)))
    {
        throw FileReadError(std::string(sf_strerror (NULL)) + " [" + filePath + "]");
    }

    //cout << "Successful read of " << filePath << endl;
    //cout << "channels: " << sfinfo.channels
    //<< ", sample rate: " << sfinfo.samplerate
    //<< ", format: " << sfinfo.format
    //<< ", frames: " << sfinfo.frames << endl;
    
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
void LookupTable::WriteSample(std::size_t index, double value)
{
    assert(table.size()!=0);
    table.at(index) = value;
}
void LookupTable::Resize(std::size_t tableSize)
{
    //std::cout << "\nLookupTable::Resize() called with tableSize = " << tableSize << std::endl;
    table.resize(tableSize,0);
    //std::cout << "new table size = " << table.size() << std::endl << std::endl;
}
void LookupTable::Reset()
{
    for(auto & eachSample : table) eachSample = 0;
}

void GenerateWavetable(WaveShape shape, LookupTable & buffer)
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
void GenerateCosineTable(LookupTable & buffer)
{
    const double length = buffer.size();
    for(std::size_t frame=0; frame<length; frame++ )
    {
        const double phase = frame/length;
        buffer.WriteSample(frame, cos(2.*M_PI * phase));
    }
}
void GenerateInvertedCosineTable(LookupTable & buffer)
{
    const double length = buffer.size();
    for(std::size_t frame=0; frame<length; frame++ )
    {
        const double phase = frame/length;
        buffer.WriteSample(frame, -cos(2.*M_PI * phase));
    }
}
void GenerateSineTable(LookupTable & buffer)
{
    const double length = buffer.size();
    for(std::size_t frame=0; frame<length; frame++)
    {
        const double phase = frame/length;
        buffer.WriteSample(frame, sin(2.*M_PI * phase));
    }
}
void GenerateInvertedSineTable(LookupTable & buffer)
{
    const double length = buffer.size();
    for(std::size_t frame=0; frame<length; frame++)
    {
        const double phase = frame/length;
        buffer.WriteSample(frame, -sin(2.*M_PI * phase));
    }
}

double linearInterpolation(double sample, std::vector<double> const & table)
{
    const std::size_t index1 = floor(sample);
    const std::size_t index2 = static_cast<std::size_t>(ceil(sample))%table.size();
    //const size_t index1 = static_cast<size_t>(floor(sample));
    
    const double a = table.at(index1);
    const double b = table.at(index2);
    const double delta_i = sample - index1;
    return a + (b-a) * delta_i;
}
double hermiteInterpolation(double sample, std::vector<double> const & table)
{
    if(sample < 0 || sample >= table.size()) throw std::invalid_argument("sample index out of range");

    double temp = floor(sample - 1.);
    while(temp < 0) temp += table.size();

    const size_t i0 = temp;
    const size_t i1 = floor(sample);
    const size_t i2 = static_cast<std::size_t>(ceil(sample))%table.size();
    const size_t i3 = static_cast<std::size_t>(ceil(sample+1))%table.size();
    
    const double y0 = table[i0];
    const double y1 = table[i1];
    const double y2 = table[i2];
    const double y3 = table[i3];

    const double x = sample - floor(sample);

    // http://musicdsp.org/showone.php?id=93
    // original
    // 4-point, 3rd-order Hermite (x-form)
    const double c0 = y1;
    const double c1 = 0.5 * (y2 - y0);
    const double c2 = y0 - 2.5 * y1 + 2. * y2 - 0.5 * y3;
    const double c3 = 1.5 * (y1 - y2) + 0.5 * (y3 - y0);
    
    return ((c3 * x + c2) * x + c1) * x + c0;
}

} // namespace lst
    
/*

 // Hermite interpolation from musicdsp.org
 // http://musicdsp.org/showone.php?id=93

// original
inline float hermite1(float x, float y0, float y1, float y2, float y3)
{
    // 4-point, 3rd-order Hermite (x-form)
    float c0 = y1;
    float c1 = 0.5f * (y2 - y0);
    float c2 = y0 - 2.5f * y1 + 2.f * y2 - 0.5f * y3;
    float c3 = 1.5f * (y1 - y2) + 0.5f * (y3 - y0);
    
    return ((c3 * x + c2) * x + c1) * x + c0;
}

// james mccartney
inline float hermite2(float x, float y0, float y1, float y2, float y3)
{
    // 4-point, 3rd-order Hermite (x-form)
    float c0 = y1;
    float c1 = 0.5f * (y2 - y0);
    float c3 = 1.5f * (y1 - y2) + 0.5f * (y3 - y0);
    float c2 = y0 - y1 + c1 - c3;
    
    return ((c3 * x + c2) * x + c1) * x + c0;
}

// james mccartney
inline float hermite3(float x, float y0, float y1, float y2, float y3)
{
    // 4-point, 3rd-order Hermite (x-form)
    float c0 = y1;
    float c1 = 0.5f * (y2 - y0);
    float y0my1 = y0 - y1;
    float c3 = (y1 - y2) + 0.5f * (y3 - y0my1 - y2);
    float c2 = y0my1 + c1 - c3;
    
    return ((c3 * x + c2) * x + c1) * x + c0;
}

// laurent de soras
inline float hermite4(float frac_pos, float xm1, float x0, float x1, float x2)
{
    const float    c     = (x1 - xm1) * 0.5f;
    const float    v     = x0 - x1;
    const float    w     = c + v;
    const float    a     = w + v + (x2 - x0) * 0.5f;
    const float    b_neg = w + a;
    
    return ((((a * frac_pos) - b_neg) * frac_pos + c) * frac_pos + x0);
}
*/

