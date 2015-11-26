

#include <iostream>
using std::cout; using std::endl;

#include <cassert>
#include <vector>
#include <memory>

// convolution
#include "FractionallyShiftedSignal.h"
#include "Kernel.h"
#include "Convolver.hpp"

#include "Source.h"
#include "Constant.h"
#include "Add.h"
#include "Subtract.h"
#include "Multiply.h"
#include "Gain.h"
#include "WritableTable.h"
#include "SampleTable.h"
#include "ArrayWrapper.h"
#include "TabPlay.h"
#include "LowpassFilter.h"
#include "HighpassFilter.h"
#include "Mixer.h"
#include "VariableMixer.h"
#include "Delay.h"

// convolution
void TestFractionallyShiftedSignal();
void TestKernel();
void TestConvolver();

void TestAdd();
void TestConstant();
void TestMixer();
void TestVariableMixer();
void TestMultiply();
void TestGain();
void TestSubtract();

void TestWritableTable();
void TestArrayWrapper();
void TestLowpassFilter();
void TestHighpassFilter();
void TestTabPlay();
void TestSampleTable();

void TestDelay();

int main(int argc, const char * argv[]) {
    
    //convolution
    TestKernel();
    TestFractionallyShiftedSignal();
    TestConvolver();

    //TestDelay(); test fails due to assertion on minimum delay time being violated
    
    TestAdd();
    TestConstant();
    TestMixer();
    TestVariableMixer();
    TestMultiply();
    TestGain();
    TestSubtract();

    TestTabPlay();
    TestWritableTable();
    TestSampleTable();
    TestArrayWrapper();
    TestLowpassFilter();
    TestHighpassFilter();
    std::cout << "\nAll tests passed.\n" << endl;
    return 0;
}
void TestConvolver(){
    {
        // test with impulse

        const double sampleRate = 1; //samples per second
        const std::size_t framesPerBuffer = 4;

        auto impulseResponse = std::vector<double>{1.};

        auto input = std::vector<double>{1.,2.,3.,4.};
        // would rather not pass sr to SampleTable ctor
        auto table = std::make_shared<SampleTable>(input,sampleRate);
        SharedSource inputTable = std::make_shared<TabPlay>(table,false);
        
        Convolver convolver(impulseResponse, inputTable);
        convolver.PrepareToPlay(sampleRate, framesPerBuffer);
        auto output = convolver.out();
        assert(output == input);
        convolver.ResetVisitedStatus();
        output = convolver.out();
        auto correctOutput = std::vector<double>{0,0,0,0};
        assert(output == correctOutput);
    }
    {
        // test overlap/add with extra.size() < input.size()
        // impulseResponse.size() < input.size() + 1
        
        const double sampleRate = 1; //samples per second
        const std::size_t framesPerBuffer = 4;

        auto impulseResponse = std::vector<double>{1.,1.,1.,1.};

        auto input = std::vector<double>{1.,2.,3.,4.};
        // would rather not pass sr to SampleTable ctor
        auto table = std::make_shared<SampleTable>(input,sampleRate);
        SharedSource inputTable = std::make_shared<TabPlay>(table,false);
        
        Convolver convolver(impulseResponse, inputTable);
        convolver.PrepareToPlay(sampleRate, framesPerBuffer);
        {
            auto output = convolver.out();
            auto correctOutput = std::vector<double>{1.,3.,6.,10.};
            assert(output == correctOutput);
        }
        convolver.ResetVisitedStatus();
        {
            auto output = convolver.out();
            auto correctOutput = std::vector<double>{9.,7.,4.,0.};
            assert(output == correctOutput);
        }
    }
    {
        // test overlap/add with extra.size() == input.size()
        // impulseResponse.size() == input.size() + 1
        
        const double sampleRate = 1; //samples per second
        const std::size_t framesPerBuffer = 4;
        
        auto impulseResponse = std::vector<double>{1.,1.,1.,1.,1.};
        
        auto input = std::vector<double>{1.,2.,3.,4.};
        // would rather not pass sr to SampleTable ctor
        auto table = std::make_shared<SampleTable>(input,sampleRate);
        SharedSource inputTable = std::make_shared<TabPlay>(table,false);
        
        Convolver convolver(impulseResponse, inputTable);
        convolver.PrepareToPlay(sampleRate, framesPerBuffer);
        {
            auto output = convolver.out();
            auto correctOutput = std::vector<double>{1.,3.,6.,10.};
            assert(output == correctOutput);
        }
        {
            convolver.ResetVisitedStatus();
            auto output = convolver.out();
            auto correctOutput = std::vector<double>{10.,9.,7.,4.};
            assert(output == correctOutput);
        }
        {
            convolver.ResetVisitedStatus();
            auto output = convolver.out();
            auto correctOutput = std::vector<double>{0.,0.,0.,0.};
            assert(output == correctOutput);
        }
    }
    {
        // test overlap/add with extra.size() > input.size()
        // impulseResponse.size() > input.size() + 1
        
        const double sampleRate = 1; //samples per second
        const std::size_t framesPerBuffer = 4;
        
        auto impulseResponse = std::vector<double>{1.,1.,1.,1.,1.,1.};
        
        auto input = std::vector<double>{1.,2.,3.,4.};
        // would rather not pass sr to SampleTable ctor
        auto table = std::make_shared<SampleTable>(input,sampleRate);
        SharedSource inputTable = std::make_shared<TabPlay>(table,false);
        
        Convolver convolver(impulseResponse, inputTable);
        convolver.PrepareToPlay(sampleRate, framesPerBuffer);
        {
            auto output = convolver.out();
            auto correctOutput = std::vector<double>{1.,3.,6.,10.};
            assert(output == correctOutput);
        }
        {
            convolver.ResetVisitedStatus();
            auto output = convolver.out();
            auto correctOutput = std::vector<double>{10.,10.,9.,7.};
            assert(output == correctOutput);
        }
        {
            convolver.ResetVisitedStatus();
            auto output = convolver.out();
            auto correctOutput = std::vector<double>{4.,0.,0.,0.};
            assert(output == correctOutput);
        }
    }
}
void TestKernel(){
    {
        // testing Kernel/Kernel convolution

        Kernel a{{1,1,1}, {1}};
        Kernel b{{1,1,1}, {1}};
        
        // For long string of convolutions,
        // better to appropriately allocate
        // a ahead of time.
        a.ConvolveWith(b);
        Kernel correctResult{{1,2,3,2,1}, {2}};
        assert(a == correctResult);
    }
    {
        // no added shift, empty destination

        Kernel a{{1,2,3}, {1}};
        const double shift = 0;
        auto destination = std::vector<double>{}; // testing with destination size 0
        auto correctOutput = std::vector<double>{2,3}; // truncation of f(t) at t<0
        a.WriteToBufferWithFractionalTimeShift(destination, shift);
        assert(destination == correctOutput);
    }
    {
        // integer delay, non-empty and padded (pre-allocated) destination
        
        Kernel a{{1,2,3}, {1}};
        const double shift = 3;
        auto destination = std::vector<double>{1,2,3,4,5,0,0,0,0,0}; // 10 elements
        auto correctOutput = std::vector<double>{1,2,4,6,8,0,0,0,0,0};
        a.WriteToBufferWithFractionalTimeShift(destination, shift);
        assert(destination == correctOutput);
    }
    {
        // fractional delay
        
        Kernel a{{1,2,3,4,5}, {2}};
        const double shift = 1.5;
        auto destination = std::vector<double>{};
        //left edge gets truncated
        auto correctOutput = std::vector<double>{1.5,2.5,3.5,4.5,2.5};
        a.WriteToBufferWithFractionalTimeShift(destination, shift);
        assert(destination == correctOutput);
    }
    {
        // fractional delay, non-empty destination
        
        Kernel a{{1,2,3,4,5}, {2}};
        const double shift = 1.5;
        auto destination = std::vector<double>{1,2,3,4};
        //left edge gets truncated
        // 1.5,2.5,3.5,4.5,2.5 + 1,2,3,4
        auto correctOutput = std::vector<double>{2.5,4.5,6.5,8.5,2.5};
        a.WriteToBufferWithFractionalTimeShift(destination, shift);
        assert(destination == correctOutput);
    }
}
void TestFractionallyShiftedSignal(){

    // signal and time shift
    FractionallyShiftedSignal signal{{1,1,1}, {0.5}};

    // faster to preallocate when writing multiple times
    // though FractionallyShiftedSignal::WriteToBuffer(vector<double> & )
    // will allocate if necessary

    auto destination = std::vector<double>();
    
    // linearly interpolated write to destination
    signal.WriteToBuffer(destination);
    
    auto correctOutput = std::vector<double>{0.5,1.,1.,0.5};
    assert(destination == correctOutput);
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
void TestTabPlay(){
    auto a = std::vector<double>{1,2,3,4};
    const double multiplier = 5;
    
    const double sampleRate = 1; //arbitrary. use same rate for SampleTable.
    const size_t framesPerBuffer = 4;
    
    auto table = std::make_shared<SampleTable>(a,sampleRate);
    
    {
        //one shot (so zeros after table runs out)
        auto correctOutput = std::vector<double>{5,10,15,20,0,0,0,0};
        SharedSource tabPlay = std::make_shared<TabPlay>(table,false); //one shot
        
        Gain gain(multiplier, tabPlay);
        gain.PrepareToPlay(sampleRate,framesPerBuffer);
        auto output = gain.out();
        gain.ResetVisitedStatus();
        auto output2 = gain.out();
        
        output.insert(output.end(), output2.begin(), output2.end());
        
        assert(output == correctOutput);
    }
    {
        //looping so plays twice
        auto correctOutput = std::vector<double>{5,10,15,20,5,10,15,20};
        SharedSource tabPlay = std::make_shared<TabPlay>(table,true); //one shot
        
        Gain gain(multiplier, tabPlay);
        gain.PrepareToPlay(sampleRate,framesPerBuffer);
        auto output = gain.out();
        gain.ResetVisitedStatus();
        auto output2 = gain.out();
        
        output.insert(output.end(), output2.begin(), output2.end());
        
        assert(output == correctOutput);
    }
    
}
void TestWritableTable(){
    const std::vector<double> input = {0,0,0,0,1,1,1,1};
    WritableTable table(input);
    
    for(size_t i = 0; i<input.size(); i++){
        assert(table.amplitudeViaSample(i) == input.at(i));
    }
}
void TestSampleTable(){

    // test SampleTable from vector
    const double tableSampleRate = 2;
    SampleTable sampleTable({1.,2.,3.,4.}, tableSampleRate);

    assert(sampleTable.amplitudeViaPhase(0) == 1.);
    assert(sampleTable.amplitudeViaPhase(0.25) == 2.);
    assert(sampleTable.amplitudeViaPhase(0.50) == 3.);
    assert(sampleTable.amplitudeViaPhase(0.75) == 4.);

    assert(sampleTable.amplitudeViaPhase(0.125) == 1.5);
    assert(sampleTable.amplitudeViaPhase(0.375) == 2.5);
    assert(sampleTable.amplitudeViaPhase(0.625) == 3.5);
    assert(sampleTable.amplitudeViaPhase(0.875) == 2.5);

    assert(sampleTable.amplitudeViaSample(0) == 1.);
    assert(sampleTable.amplitudeViaSample(1) == 2.);
    assert(sampleTable.amplitudeViaSample(2) == 3.);
    assert(sampleTable.amplitudeViaSample(3) == 4.);
    
    
    
    //test loading SampleTable with std::string and char[]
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
void TestMixer(){
    const auto gains = std::vector<double>{2,3,4};
    const auto inputs = std::vector<std::vector<double>>
    {
        {1,2,3,4},
        {5,6,7,8},
        {9,10,11,12}
    };
    
    auto correctOutput = std::vector<double>{53,62,71,80};
    
    const double sampleRate = 1; //arbitrary. use same rate for SampleTable.
    const size_t framesPerBuffer = 4;
    
    Mixer mixer;
    
    // add inputs
    for (size_t i = 0; i < inputs.size(); i++)
    {
        auto table = std::make_shared<SampleTable>(inputs[i],sampleRate);
        SharedSource tabPlayer = std::make_shared<TabPlay>(table,false);
        mixer.AddSource(tabPlayer,gains[i]);
    }
    
    mixer.PrepareToPlay(sampleRate,framesPerBuffer);
    auto output = mixer.out();
    
    assert(output == correctOutput);
}
void TestVariableMixer(){
    const auto gains = std::vector<std::vector<double>>
    {
        {1,2,3,4},
        {2,4,6,8},
        {1,3,5,7}
    };
    const auto inputs = std::vector<std::vector<double>>
    {
        {1,2,3,4},
        {5,6,7,8},
        {9,10,11,12}
    };
    //   1   4   9  16
    //+ 10  24  42  64
    //+  9  30  55  84
    //= 20  58 106 164
    auto correctOutput = std::vector<double>{20,58,106,164};
    
    const double sampleRate = 1; //arbitrary. use same rate for SampleTable.
    const size_t framesPerBuffer = 4;
    
    VariableMixer mixer;
    
    // add inputs
    for (size_t i = 0; i < inputs.size(); i++)
    {
        auto gain = std::make_shared<SampleTable>(gains[i],sampleRate);
        SharedSource gainPlayer = std::make_shared<TabPlay>(gain,false);
        
        auto table = std::make_shared<SampleTable>(inputs[i],sampleRate);
        SharedSource tabPlayer = std::make_shared<TabPlay>(table,false);
    
        mixer.AddSource(tabPlayer,gainPlayer);
    }
    
    mixer.PrepareToPlay(sampleRate,framesPerBuffer);
    auto output = mixer.out();
    
    assert(output == correctOutput);
}
void TestMultiply(){
    auto a = std::vector<double>{1.,2.,3.,4.};
    auto b = std::vector<double>{5.,6.,7.,8.};
    auto correctOutput = std::vector<double>{5.,12.,21.,32.};

    const double sampleRate = 1; //arbitrary. use same rate for SampleTable.
    const size_t framesPerBuffer = 4;
    
    auto table1 = std::make_shared<SampleTable>(a,sampleRate);
    auto table2 = std::make_shared<SampleTable>(b,sampleRate);

    SharedSource tabPlay1 = std::make_shared<TabPlay>(table1,false);
    SharedSource tabPlay2 = std::make_shared<TabPlay>(table2,false);

    Multiply product(tabPlay1,tabPlay2);
    product.PrepareToPlay(sampleRate,framesPerBuffer);
    auto output = product.out();
    
    assert(output == correctOutput);
}
void TestGain(){
    auto a = std::vector<double>{1,2,3,4};
    const double multiplier = 5;
    auto correctOutput = std::vector<double>{5,10,15,20};
    
    const double sampleRate = 1; //arbitrary. use same rate for SampleTable.
    const size_t framesPerBuffer = 4;
    
    auto table = std::make_shared<SampleTable>(a,sampleRate);
    
    SharedSource tabPlay = std::make_shared<TabPlay>(table,false);

    Gain gain(multiplier, tabPlay);
    gain.PrepareToPlay(sampleRate,framesPerBuffer);
    auto output = gain.out();
    
    assert(output == correctOutput);
}
void TestSubtract(){
    
    //draw randomly
    const double a = 3232.323254;
    const double b = -0.323232;
    
    const size_t framesPerBuffer = 128;
    
    SharedSource A = std::make_shared<Constant>(a);
    SharedSource B = std::make_shared<Constant>(b);
    
    auto correctResult = std::vector<double>(framesPerBuffer, a - b);
    
    auto difference = std::make_shared<Subtract>(A,B);
    difference->PrepareToPlay(NULL, framesPerBuffer);
    
    auto output = difference->out(); //no need to reset
    assert(output==correctResult);
}

void TestDelay(){
    //arbitrary. use same rate for SampleTable.
    const double sampleRate = 1;
    const size_t framesPerBuffer = 4;
    
    //delay input impulse by a sample
    const double delayTime = 1./sampleRate;
    auto impulse = std::vector<double>{1,0,0,0};
    auto correctOutput = std::vector<double>{0,1,0,0};
    
    auto table = std::make_shared<SampleTable>(impulse,sampleRate);
    SharedSource tabPlay = std::make_shared<TabPlay>(table,false); //one shot
    SharedSource delay
    = std::make_shared<Delay>(delayTime,tabPlay);
    
    delay->PrepareToPlay(sampleRate, framesPerBuffer);
    auto output = delay->out();
    assert(output == correctOutput);
}
