
#include "WritableTable.h"
#include <iostream>
#include <cassert>

WritableTable::WritableTable(std::size_t size){
    table = std::vector<double>(size,0);
}
WritableTable::WritableTable(std::vector<double> const & samples)
:table(samples)
{}
void WritableTable::WriteSample(std::size_t index, double value){
    if(index==0){
        std::cout << "\nWritableTable::WriteSample table address: " << this << std::endl;
        std::cout << "table size: " << table.size() << std::endl << std::endl;
    }
    assert(table.size()!=0);
    table.at(index) = value;
}

//linear interpolation
double WritableTable::amplitudeViaPhase(double phase) const{
    const std::size_t totalSamples = table.size();
    const double sample = totalSamples * phase;
    return linearInterpolation(sample,table);
}
/*
//linear interpolation
double WritableTable::amplitudeViaSample(double sample) const{
    return linearInterpolation(sample,table);
}
 */
double WritableTable::amplitudeViaSample(std::size_t sample) const{
    return table.at(sample);
}

std::size_t WritableTable::length() const{return table.size();}
void WritableTable::Resize(std::size_t tableSize){
    std::cout << "\nWritableTable::Resize() called" << std::endl;
    table.resize(tableSize,0);
    std::cout << "new table size = " << table.size() << std::endl << std::endl;
}
void WritableTable::Reset(){
    table.clear();
}
bool WritableTable::InitializeWavetable(){
    //values are already 0
    return true;
}
double WritableTable::linearInterpolation(double sample, std::vector<double> const & table) const{
    const std::size_t index1 = floor(sample);
    const std::size_t index2 = static_cast<std::size_t>(ceil(sample))%table.size();
    const double a = table.at(index1);
    const double b = table.at(index2);
    const double delta_i = sample - index1;
    return a + (b-a) * delta_i;
}
