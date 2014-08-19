
#include "BasicTable.h"
#include <iostream>

///Basic implementation of Table interface. Convenience functions to load sine and cosine waveforms.

BasicTable::BasicTable(){}

BasicTable::BasicTable(int size)
:mTable(size,0){}

//initialize with a vector of samples
BasicTable::BasicTable(std::vector<double> const & samples)
:mTable(samples){}

BasicTable::BasicTable(Shapes shape, int size)
:mTable(size,0)
{
    switch (shape) {
        case Shapes::SINE:
            GenerateSineTable(); break;
        case Shapes::COSINE:
            GenerateCosineTable(); break;
        default:
            break;
    }
}


//write sample to the buffer
void BasicTable::WriteAmplitude(int sample, double amplitude){
    mTable.at(sample) = amplitude;
}

void BasicTable::GenerateCosineTable(){
    for( int frame=0; frame<length(); frame++ ){
        mTable.at(frame) = cos( ((double)frame/length()) * M_PI * 2. );
    }
}
void BasicTable::GenerateSineTable(){
    for( int frame=0; frame<length(); frame++ ){
        mTable.at(frame) = sin( ((double)frame/length()) * M_PI * 2. );
    }
}

//look up value
double BasicTable::amplitudeViaPhase(double phase) const{
    //performs interpolation
    const int tableSize = mTable.size();
    const double sample = tableSize*phase;
    const int index1 = floor(sample);
    const int index2 = (int)ceil(sample)%tableSize;
    return linearInterpolation(mTable.at(index1), mTable.at(index2), sample-index1);
}
double BasicTable::amplitudeViaSample(double sample) const{
    //performs interpolation
    const int index1 = floor(sample);
    const int index2 = (int)ceil(sample)%mTable.size();
    return linearInterpolation(mTable.at(index1),mTable.at(index2),sample-index1);
}
double BasicTable::amplitudeViaSample(int sample) const{
    //no interpolation
    return mTable.at(sample);
}

int BasicTable::length() const{return (int)mTable.size();}
void BasicTable::Resize(int tableSize){
    mTable.resize(tableSize,0);
}
void BasicTable::WriteArrayToBufferVector(double const * const array, int length){
    std::cout << "size of table: " << mTable.size() << std::endl;
    for(int i=0; i < length; i++){
        mTable.at(i)=array[i];
    }
}

bool BasicTable::InitializeWavetable(){
    //values are already 0
    return true;
}
double BasicTable::linearInterpolation(double a, double b, double distance) const{
    //distance is 0 to 1
    return a + (b-a)*distance;
}