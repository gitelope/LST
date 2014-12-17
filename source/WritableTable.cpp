
#include "WritableTable.h"

WritableTable::WritableTable(std::size_t size){
    mTable = std::vector<double>(size,0);
}
void WritableTable::WriteSample(std::size_t index, double value){
    mTable.at(index) = value;
}

//linear interpolation
double WritableTable::amplitudeViaPhase(double phase) const{
    const std::size_t totalSamples = mTable.size();
    const double sample = totalSamples * phase;
    return linearInterpolation(sample,mTable);
}
//linear interpolation
double WritableTable::amplitudeViaSample(double sample) const{
    return linearInterpolation(sample,mTable);
}
//no interpolation
double WritableTable::amplitudeViaSample(std::size_t sample) const{
    return mTable.at(sample);
}

std::size_t WritableTable::length() const{return mTable.size();}
void WritableTable::Resize(std::size_t tableSize){
    mTable.resize(tableSize,0);
}
void WritableTable::Reset(){
    mTable = std::vector<double>(mTable.size(),0);
}
bool WritableTable::InitializeWavetable(){
    //values are already 0
    return true;
}
double WritableTable::linearInterpolation(double sample, std::vector<double> const & table) const{
    const std::size_t index1 = floor(sample);
    const std::size_t index2 = static_cast<std::size_t>(ceil(sample))%mTable.size();
    const double a = table.at(index1);
    const double b = table.at(index2);
    const double delta_i = sample - index1;
    return a + (b-a) * delta_i;
}
