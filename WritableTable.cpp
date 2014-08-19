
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
int WritableTable::length() const{return (int)mTable.size();}
void WritableTable::Resize(int tableSize){
    mTable.resize(tableSize,0);
}
void WritableTable::Reset(){
    mTable = std::vector<double>(mTable.size(),0);
}
/*
 
 //Consider using these instead
 
 double amplitudeViaPhase(double phase) const{
 double sample = table.size()*phase;
 int index1 = floor(sample);
 int index2 = (int)ceil(sample)%(int)table.size();
 return linearInterpolation(table.at(index1),table.at(index2),sample-index1);
 }
 double amplitudeViaSample(double sample) const{
 int index1 = (int)floor(sample);
 int index2 = (int)ceil(sample)%(int)table.size();
 return linearInterpolation(table.at(index1),table.at(index2),sample-index1);
 }
 double amplitudeViaSample(int sample) const{
 return table.at(sample); //no interpolation needed
 }
 */

bool WritableTable::InitializeWavetable(){
    //values are already 0
    return true;
}
double WritableTable::linearInterpolation(double a, double b, double distance) const{
    //distance is 0 to 1
    return a + (b-a)*distance;
}
