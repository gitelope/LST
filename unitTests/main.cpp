

#include <iostream>
using std::cout; using std::endl;

#include <cassert>
#include <vector>
#include <memory>

#include "Source.h"
#include "Constant.h"
#include "Add.h"
#include "WritableTable.h"
#include "SampleTable.h"
#include "ArrayWrapper.h"
#include "TabPlay.h"
#include "LowpassFilter.h"
#include "HighpassFilter.h"

void TestConstant();
void TestAdd();
void TestWritableTable();
void TestArrayWrapper();
void TestLowpassFilter();
void TestHighpassFilter();

int main(int argc, const char * argv[]) {
    
    TestConstant(); //cout << "Constant passed." << endl;
    TestAdd(); //cout << "Add passed." << endl;
    TestWritableTable();
    TestArrayWrapper();
    TestLowpassFilter();
    TestHighpassFilter();
    std::cout << "\nAll tests passed.\n" << endl;
    return 0;
}
void TestLowpassFilter(){
    /*
    worked out in Matlab:
    f = 0.1592 = 1/(2*pi)
    RC = 1
    sr = 1
    alpha = 0.5000
    x = 0    32    64    96    64    32
    y = 0    16    40    68    66    49
    fpb = 3
    buffers = 2
    */
    const double gain = 1.0;
    const double frequency = 1./(2.*M_PI);
    const size_t framesPerBuffer = 3;
    const double sampleRate = 1; //samples per second
    
    auto input = std::vector<double>{0, 32, 64, 96, 64, 32};
    auto correctOutput = std::vector<double>{0, 16, 40, 68, 66, 49};

    SharedSampleTable table = std::make_shared<SampleTable>(input,sampleRate);
    SharedSource inputTable = std::make_shared<TabPlay>(table,false);
    
    SharedSource lpf = std::make_shared<LowpassFilter>(frequency,gain,inputTable);
    lpf->PrepareToPlay(sampleRate, framesPerBuffer);
    
    //test handling of history by requesting more than one buffer
    auto out = lpf->out();
    lpf->ResetVisitedStatus(); //ready for next buffer
    auto out2 = lpf->out();

    //concatenate output buffers
    out.insert( out.end(), out2.begin(), out2.end() );
    if( out != correctOutput){
        for( auto const & eachSample : out){
            cout << eachSample << " ";
        }
        cout << endl;
        for( auto const & eachSample : correctOutput){
            cout << eachSample << " ";
        }
        cout << endl;
    }

    assert( out == correctOutput );
}
void TestHighpassFilter(){
    /*
     worked out in Matlab:
     f = 0.1592 = 1/(2*pi)
     RC = 1
     sr = 1
     alpha = 0.5000
     x = 0    32    64    96    64    32
     y = 0    16    24    28    -2    -17
     fpb = 3
     buffers = 2
     */
    const double gain = 1.0;
    const double frequency = 1./(2.*M_PI);
    const size_t framesPerBuffer = 3;
    const double sampleRate = 1; //samples per second
    
    auto input = std::vector<double>{0, 32, 64, 96, 64, 32};
    auto correctOutput = std::vector<double>{0, 16, 24, 28, -2, -17};
    
    SharedSampleTable table = std::make_shared<SampleTable>(input,sampleRate);
    SharedSource inputTable = std::make_shared<TabPlay>(table,false);
    
    SharedSource hpf = std::make_shared<HighpassFilter>(frequency,gain,inputTable);
    hpf->PrepareToPlay(sampleRate, framesPerBuffer);
    
    //test handling of history by requesting more than one buffer
    auto out = hpf->out();
    hpf->ResetVisitedStatus(); //ready for next buffer
    auto out2 = hpf->out();
    
    //concatenate output buffers
    out.insert( out.end(), out2.begin(), out2.end() );
    if( out != correctOutput){
        for( auto const & eachSample : out){
            cout << eachSample << " ";
        }
        cout << endl;
        for( auto const & eachSample : correctOutput){
            cout << eachSample << " ";
        }
        cout << endl;
    }
    
    assert( out == correctOutput );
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

    //Since Constant is always a leaf node (no input) only output,
    //there is no need to test feedback. Also, no streaming (variable)
    //input parameters.

    //Any need to test ResetVisitedStatus?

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
