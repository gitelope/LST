

#include <iostream>
using std::cout; using std::endl;

#include <cassert>

#include "Source.h"
#include "Constant.h"
#include "Adder.h"
#include "WritableTable.h"

void TestConstant();
void TestAdder();
void TestWritableTable();

bool equal(std::vector<double> const & a, std::vector<double> const & b);

int main(int argc, const char * argv[]) {
    TestConstant(); //cout << "Constant passed." << endl;
    TestAdder(); //cout << "Adder passed." << endl;
    TestWritableTable();
    std::cout << "\nAll tests passed.\n" << endl;
    return 0;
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
void TestAdder(){
    
    //draw randomly
    const double a = 3232.323254;
    const double b = -0.323232;
    
    const size_t framesPerBuffer = 128;
    
    SharedSource A = std::make_shared<Constant>(a,framesPerBuffer);
    SharedSource B = std::make_shared<Constant>(b,framesPerBuffer);
    
    auto correctResult = std::vector<double>(framesPerBuffer,a+b);
    
    Adder adder (A,B,framesPerBuffer);
    
    auto output = adder.out(); //no need to reset
    
    assert(equal(output,correctResult));
}
void TestWritableTable(){
    const std::vector<double> input = {0,0,0,0,1,1,1,1};
    WritableTable table(input);
    
    for(size_t i = 0; i<input.size(); i++){
        assert(table.amplitudeViaSample(i) == input.at(i));
    }
}
bool equal(std::vector<double> const & a, std::vector<double> const & b){
    if(a.size()!=b.size()) return false;
    for(size_t i=0; i<a.size(); i++){
        if(a.at(i)!=b.at(i)) return false;
    }
    return true;
}