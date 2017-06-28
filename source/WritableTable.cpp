
#include "WritableTable.h"
#include <iostream>
#include <cassert>

WritableTable::WritableTable(){}
WritableTable::WritableTable(std::size_t size)
{
    table = std::vector<double>(size,0);
}
WritableTable::WritableTable(std::vector<double> const & samples)
:table(samples)
{}
void WritableTable::WriteSample(std::size_t index, double value)
{
    assert(table.size()!=0);
    table.at(index) = value;
}

//linear interpolation
double WritableTable::amplitudeViaPhase(double phase) const
{
    assert(table.size()!=0);
    return linearInterpolation(table.size() * phase,table);
}
double WritableTable::amplitudeViaPhaseReversePlayback(double phase) const
{
    // return the sample that ends here, i.e. starts one sample earlier.
    assert(table.size()!=0);
    double sampleIndex = table.size()*phase - 1.;
    if(sampleIndex < 0) sampleIndex += table.size();
    if(sampleIndex >= table.size()) sampleIndex -= table.size();
    assert(sampleIndex>=0 && sampleIndex<table.size());
    return linearInterpolation(sampleIndex, table);
}

//linear interpolation
double WritableTable::amplitudeViaSample(double sample) const
{
    assert(table.size()!=0);
    return linearInterpolation(sample, table);
}

double WritableTable::amplitudeViaWholeNumberSample(std::size_t sample) const
{
    assert(table.size()!=0 && sample<table.size());
    return table[sample];
}

std::size_t WritableTable::size() const{ return table.size(); }
void WritableTable::Resize(std::size_t tableSize)
{
    //std::cout << "\nWritableTable::Resize() called with tableSize = " << tableSize << std::endl;
    table.resize(tableSize,0);
    //std::cout << "new table size = " << table.size() << std::endl << std::endl;
}
void WritableTable::Reset()
{
    for(auto eachSample : table) eachSample = 0;
}
double WritableTable::linearInterpolation(double sample, std::vector<double> const & table) const
{
    assert(table.size()!=0);
    const std::size_t index1 = floor(sample);
    const std::size_t index2 = static_cast<std::size_t>(ceil(sample))%table.size();
    const double a = table.at(index1);
    const double b = table.at(index2);
    const double delta_i = sample - index1;
    return a + (b-a) * delta_i;
}

void GenerateWavetable(WaveShape shape, WritableTable & buffer)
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
void GenerateCosineTable(WritableTable & buffer)
{
    const double length = buffer.size();
    for(std::size_t frame=0; frame<length; frame++ )
    {
        const double phase = frame/length;
        buffer.WriteSample(frame, cos(2.*M_PI * phase));
    }
}
void GenerateInvertedCosineTable(WritableTable & buffer)
{
    const double length = buffer.size();
    for(std::size_t frame=0; frame<length; frame++ )
    {
        const double phase = frame/length;
        buffer.WriteSample(frame, -cos(2.*M_PI * phase));
    }
}
void GenerateSineTable(WritableTable & buffer)
{
    const double length = buffer.size();
    for(std::size_t frame=0; frame<length; frame++)
    {
        const double phase = frame/length;
        buffer.WriteSample(frame, sin(2.*M_PI * phase));
    }
}
void GenerateInvertedSineTable(WritableTable & buffer)
{
    const double length = buffer.size();
    for(std::size_t frame=0; frame<length; frame++)
    {
        const double phase = frame/length;
        buffer.WriteSample(frame, -sin(2.*M_PI * phase));
    }
}
