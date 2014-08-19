
#include "WritableTable.h"

WritableTable::WritableTable(int size){
    mTable = std::vector<double>(size,0);
}
void WritableTable::WriteSample(int index, double value){
    mTable.at(index) = value;
}
double WritableTable::amplitudeViaPhase(double phase) const{
    int tableSize = (int)mTable.size();
    return linearInterpolation(mTable.at((int)floor(tableSize*phase)),
                               mTable.at((int)ceil(tableSize*phase)%tableSize),
                               tableSize*phase-floor(tableSize*phase));
} //performs interpolation
double WritableTable::amplitudeViaSample(double sample) const{
    
    if(sample==mTable.size()) return mTable.at(0);
    
    const int a = floor(sample);
    int b = ceil(sample);
    
    if (b==mTable.size()) b = 0; //wrap around.  second sample is the first.
    
    //proposed replace above two lines with:
    //int b = (int)ceil(sample)%mTable.size();
    
    return linearInterpolation(mTable.at(a),mTable.at(b),sample-a);
} //performs interpolation
double WritableTable::amplitudeViaSample(int sample) const{
    return mTable.at(sample);
} //no interpolation
size_t WritableTable::length() const{return mTable.size();}
void WritableTable::Resize(int tableSize){
    mTable.resize(tableSize,0);
}
void WritableTable::Reset(){
    mTable = std::vector<double>(mTable.size(),0);
}
bool WritableTable::InitializeWavetable(){
    //values are already 0
    return true;
}
double WritableTable::linearInterpolation(double a, double b, double distance) const{
    //distance is 0 to 1
    return a + (b-a)*distance;
}
