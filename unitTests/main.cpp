

#include <iostream>
using std::cout; using std::endl;

#include <cassert>

#include "Source.h"
#include "Constant.h"
#include "Sum.h"
#include "WritableTable.h"
#include "ArrayWrapper.h"

void TestConstant();
void TestSum();
void TestWritableTable();
void TestArrayWrapper();

template <typename NumericType>
bool equal(std::vector<NumericType> const & a, std::vector<NumericType> const & b);

template <typename NumericType>
bool equal(NumericType * a, std::vector<NumericType> const & b);


int main(int argc, const char * argv[]) {
    TestConstant(); //cout << "Constant passed." << endl;
    TestSum(); //cout << "Sum passed." << endl;
    TestWritableTable();
    TestArrayWrapper();
    std::cout << "\nAll tests passed.\n" << endl;
    return 0;
}
void TestArrayWrapper(){
    float input[] = {1.0,2.0,3.0,4.0};
    ArrayWrapper aw;
    aw.LoadArray(input, 4);
    auto output = aw.out();
    for(size_t i=0; i<output.size(); ++i){
        assert(output.at(i)==input[i]);
    }
}
void TestConstant(){
    //pick randomly instead
    const double a = -212128798.987987;
    
    const size_t framesPerBuffer = 128;
    auto correctResult = std::vector<double>(framesPerBuffer,a);
    auto incorrectResult = std::vector<double>(framesPerBuffer,a*2);
    
    SharedSource constant = std::make_shared<Constant>(a,framesPerBuffer);
    
    auto output = constant->out(); //no need to reset
    
    assert(equal(output,correctResult));
    assert(!equal(output,incorrectResult));
}
void TestSum(){
    
    //draw randomly
    const double a = 3232.323254;
    const double b = -0.323232;
    
    const size_t framesPerBuffer = 128;
    
    auto A = std::make_shared<Constant>(a,framesPerBuffer);
    auto B = std::make_shared<Constant>(b,framesPerBuffer);
    
    auto correctResult = std::vector<double>(framesPerBuffer,a+b);
    
    SharedSource sharedSourceA = A;
    SharedSource sharedSourceB = B;
    auto sum = std::make_shared<Sum>(sharedSourceA,sharedSourceB,framesPerBuffer);
    
    auto output = sum->out(); //no need to reset
    assert(equal(output,correctResult));
}
void TestWritableTable(){
    const std::vector<double> input = {0,0,0,0,1,1,1,1};
    WritableTable table(input);
    
    for(size_t i = 0; i<input.size(); i++){
        assert(table.amplitudeViaSample(i) == input.at(i));
    }
}
template <typename NumericType>
bool equal(std::vector<NumericType> const & a, std::vector<NumericType> const & b){
    if(a.size()!=b.size()) return false;
    for(size_t i=0; i<a.size(); i++){
        if(a.at(i)!=b.at(i)) return false;
    }
    return true;
}
/*
template <typename NumericType>
bool equal(NumericType * a, std::vector<NumericType> const & b){
    for(size_t i=0; i<b.size(); ++i){
        if(a[i]!= b.at(i)) return false;
    }
    return true;
}
*/