

#include <iostream>
using std::cout; using std::endl;

#include <cassert>

#include "Source.h"
#include "Constant.h"
#include "Sum.h"
#include "WritableTable.h"
#include "BufferSizeNotifier.h"
#include "BufferSizeObserver.h"

void TestConstant();
void TestSum();
void TestWritableTable();

bool equal(std::vector<double> const & a, std::vector<double> const & b);

int main(int argc, const char * argv[]) {
    TestConstant(); //cout << "Constant passed." << endl;
    TestSum(); //cout << "Sum passed." << endl;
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
    
    
    //make the constants observant, too. ugh.
    
    BufferSizeNotifier bsn(128);
    
    std::shared_ptr<BufferSizeObserver> observingSum = sum;
    bsn.RegisterObserver(observingSum);
    
    std::shared_ptr<BufferSizeObserver> observerA = A;
    bsn.RegisterObserver(observerA);
    
    std::shared_ptr<BufferSizeObserver> observerB = B;
    bsn.RegisterObserver(observerB);
    
    auto output = sum->out(); //no need to reset
    
    assert(equal(output,correctResult));
    
    cout << output.size() << endl;
    
    bsn.SetFramesPerBuffer(256);
    
    output = sum->out();
    
    cout << output.size() << endl;
    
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