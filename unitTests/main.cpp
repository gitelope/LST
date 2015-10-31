

#include <iostream>
using std::cout; using std::endl;

#include <cassert>
#include <vector>

#include "Source.h"
#include "Constant.h"
#include "Add.h"
#include "WritableTable.h"
#include "ArrayWrapper.h"

void TestConstant();
void TestAdd();
void TestWritableTable();
void TestArrayWrapper();

int main(int argc, const char * argv[]) {
    
    TestConstant(); //cout << "Constant passed." << endl;
    TestAdd(); //cout << "Add passed." << endl;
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
    
    SharedSource constant = std::make_shared<Constant>(a);
    constant->PrepareToPlay(NULL, framesPerBuffer);

    auto output = constant->out(); //no need to reset
    
    assert(output==correctResult);
    assert(output!=incorrectResult);
}
void TestAdd(){
    
    //draw randomly
    const double a = 3232.323254;
    const double b = -0.323232;
    
    const size_t framesPerBuffer = 128;
    
    SharedSource A = std::make_shared<Constant>(a);
    SharedSource B = std::make_shared<Constant>(b);
    
    auto correctResult = std::vector<double>(framesPerBuffer,a+b);

    auto add = std::make_shared<Add>(A,B);
    add->PrepareToPlay(NULL, framesPerBuffer);
    
    auto output = add->out(); //no need to reset
    assert(output==correctResult);
}
void TestWritableTable(){
    const std::vector<double> input = {0,0,0,0,1,1,1,1};
    WritableTable table(input);
    
    for(size_t i = 0; i<input.size(); i++){
        assert(table.amplitudeViaSample(i) == input.at(i));
    }
}
