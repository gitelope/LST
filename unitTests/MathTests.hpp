
#ifndef MathTests_h
#define MathTests_h

#include "Add.h"
#include "Constant.h"
#include "Gain.h"
#include "Multiply.h"
#include "Mixer.h"
#include "VariableMixer.h"
#include "Source.h"
#include "Subtract.h"


void TestMath();
void TestAdd();
void TestConstant();
void TestMixer();
void TestVariableMixer();
void TestMultiply();
void TestGain();
void TestSubtract();

void TestMath()
{
    TestConstant();
    TestAdd();
    TestSubtract();
    TestMultiply();
    TestGain();
    TestMixer();
    TestVariableMixer();
    std::cout << "passed - simple mathematical operations" << endl;
}

void TestAdd()
{
    
    //draw randomly
    const double a = 3232.323254;
    const double b = -0.323232;
    
    const size_t framesPerBuffer = 128;
    
    SharedSource A = std::make_shared<Constant>(a);
    SharedSource B = std::make_shared<Constant>(b);
    
    auto correctResult = std::vector<double>(framesPerBuffer,a+b);
    
    auto add = std::make_shared<Add>(A,B);
    add->PrepareToPlay(NULL, framesPerBuffer);
    
    long long tick = 0;
    auto output = add->out( tick++ * framesPerBuffer );
    assert(areEqual(output, correctResult, THRESHOLD));
}
void TestConstant()
{
    //Since Constant is always a leaf node (no input) only output,
    //there is no need to test feedback. Also, no streaming (variable)
    //input parameters.
    
    //pick randomly instead
    const double a = -212128798.987987;
    
    const size_t framesPerBuffer = 128;
    auto correctResult = std::vector<double>(framesPerBuffer,a);
    auto incorrectResult = std::vector<double>(framesPerBuffer,a*2);
    
    SharedSource constant = std::make_shared<Constant>(a);
    constant->PrepareToPlay(NULL, framesPerBuffer);
    
    long long tick = 0;
    auto output = constant->out( tick++ * framesPerBuffer );
    
    assert(areEqual(output, correctResult, THRESHOLD));
    assert(!areEqual(output, incorrectResult, THRESHOLD));
}
void TestMixer()
{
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
    
    long long tick = 0;
    auto output = mixer.out( tick++ * framesPerBuffer );
    
    assert(areEqual(output, correctOutput, THRESHOLD));
}
void TestVariableMixer()
{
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
    
    long long tick = 0;
    auto output = mixer.out( tick++ * framesPerBuffer );
    
    assert(areEqual(output, correctOutput, THRESHOLD));
}
void TestMultiply()
{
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
    
    long long tick = 0;
    auto output = product.out( tick++ * framesPerBuffer );
    
    assert(areEqual(output, correctOutput, THRESHOLD));
}
void TestGain()
{
    auto a = std::vector<double>{1,2,3,4};
    const double multiplier = 5;
    auto correctOutput = std::vector<double>{5,10,15,20};
    
    const double sampleRate = 1; //arbitrary. use same rate for SampleTable.
    const size_t framesPerBuffer = 4;
    
    auto table = std::make_shared<SampleTable>(a,sampleRate);
    
    SharedSource tabPlay = std::make_shared<TabPlay>(table,false);
    
    Gain gain(multiplier, tabPlay);
    gain.PrepareToPlay(sampleRate,framesPerBuffer);
    
    long long tick = 0;
    auto output = gain.out( tick++ * framesPerBuffer );
    
    assert(areEqual(output, correctOutput, THRESHOLD));
}
void TestSubtract()
{
    
    //draw randomly
    const double a = 3232.323254;
    const double b = -0.323232;
    
    const size_t framesPerBuffer = 128;
    
    SharedSource A = std::make_shared<Constant>(a);
    SharedSource B = std::make_shared<Constant>(b);
    
    auto correctResult = std::vector<double>(framesPerBuffer, a - b);
    
    auto difference = std::make_shared<Subtract>(A,B);
    difference->PrepareToPlay(NULL, framesPerBuffer);
    
    long long tick = 0;
    auto output = difference->out( tick++ * framesPerBuffer ); //no need to reset
    assert(areEqual(output, correctResult, THRESHOLD));
}

#endif
