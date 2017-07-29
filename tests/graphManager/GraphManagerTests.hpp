
#ifndef GraphManagerTests_hpp
#define GraphManagerTests_hpp

#include <iostream>
#include "GraphManager.hpp"
#include "SquareRoot.hpp"

void RunTest_ParentAnd2Children(TestLog &);
void RunTest_Cycle(TestLog &);
void RunTest_UpmixingDiamond(TestLog &);
void RunTest_DiamondWithCycle(TestLog &);

void TestGraphManager(TestLog & log)
{
    RunTest_ParentAnd2Children(log);
    RunTest_Cycle(log);
    RunTest_UpmixingDiamond(log);
    RunTest_DiamondWithCycle(log);

    cout << "passed - graph manager and Source ABC" << endl;
}

void RunTest_ParentAnd2Children(TestLog & log)
{
    
    //[a+b]
    //  ^
    //  |
    //  +
    // ^ ^
    // | |
    // a b
    const double sampleRate = 48000;
    const size_t framesPerBuffer = 4;
    
    // why not just use random doubles?
    Constant a(6);
    Constant b(8);
    Add add(&a,&b);
    
    GraphManager graphManager(&add);
    graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
    const auto output = graphManager.out();
    for( const auto eachSample : output )
    {
        assert(eachSample==14);
    }
}

void RunTest_Cycle(TestLog & log)
{
    //  ^
    //  |
    //  *2
    // ^  |
    // |  v
    //  +
    //  ^
    //  |
    //  1
    //
    
    // out[n] = (1 + out[n-1]) * 2
    // out[0] = 2;
    const double sampleRate = 48000;
    const size_t framesPerBuffer = 4;
    Constant one(1);
    Add add;
    Gain times2(2.,&add);
    add.SetInputs(&one,&times2);
    
    GraphManager graphManager(&times2);
    graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
    {
        const auto output = graphManager.out();
        for( const auto eachSample : output ) assert(eachSample==2);
    }
    {
        const auto output = graphManager.out();
        for( const auto eachSample : output ) assert(eachSample==6);
    }
    {
        const auto output = graphManager.out();
        for( const auto eachSample : output ) assert(eachSample==14);
    }
}

void RunTest_UpmixingDiamond(TestLog & log)
{
    // [2*sqrt(a)]
    //      ^
    //      |
    //      +
    //  ^       ^
    //  |       |
    // sqrt   sqrt
    //      ^
    //      |
    //      a
    const double value = 9;
    const double correctAnswer = 6;
    Constant constant(value);
    SquareRoot sqrtA(&constant);
    SquareRoot sqrtB(&constant);
    Add sum(&sqrtA,&sqrtB);
    
    GraphManager graphManager(&sum);
    graphManager.PrepareToPlay(48000, 7);
    {
        const auto output = graphManager.out();
        for( const auto eachSample : output ) assert(eachSample==correctAnswer);
    }
    {
        const auto output = graphManager.out();
        for( const auto eachSample : output ) assert(eachSample==correctAnswer);
    }
}

void RunTest_DiamondWithCycle(TestLog & log)
{
    //    ^
    //    |
    //    +       // addC
    // ^     ^
    // |     |
    //   ->
    // +     +    // addA, addB
    //    <-
    // ^     ^
    // |     |
    // constant
    
    {
        // constant feeds into left and left inputs
        Constant one(1);
        Add addA;
        Add addB(&one, &addA);
        addA.SetInputs(&one, &addB);
        Add addC(&addA, &addB);
        
        GraphManager graphManager(&addC);
        graphManager.PrepareToPlay(48000, 7);
        const auto a = std::vector<double>{3,7,11,15,19};
        for(size_t i=0; i < a.size(); i++)
        {
            const auto output = graphManager.out();
            for( const auto eachSample : output ) assert(eachSample==a[i]);
        }
    }
    {
        // constant feeds into left and right inputs
        Constant one(1);
        Add addA;
        Add addB(&addA, &one);
        addA.SetInputs(&one, &addB);
        Add addC(&addA, &addB);
        
        GraphManager graphManager(&addC);
        graphManager.PrepareToPlay(48000, 7);
        const auto a = std::vector<double>{3,7,11,15,19};
        for(size_t i=0; i < a.size(); i++)
        {
            const auto output = graphManager.out();
            for( const auto eachSample : output ) assert(eachSample==a[i]);
        }
    }
    {
        // constant feeds into right and left inputs
        Constant one(1);
        Add addA;
        Add addB(&one, &addA);
        addA.SetInputs(&addB, &one);
        Add addC(&addA, &addB);
        
        GraphManager graphManager(&addC);
        graphManager.PrepareToPlay(48000, 7);
        const auto a = std::vector<double>{3,7,11,15,19};
        for(size_t i=0; i < a.size(); i++)
        {
            const auto output = graphManager.out();
            for( const auto eachSample : output ) assert(eachSample==a[i]);
        }
    }
    {
        // constant feeds into right and right inputs
        Constant one(1);
        Add addA;
        Add addB(&addA, &one);
        addA.SetInputs(&addB, &one);
        Add addC(&addA, &addB);
        
        GraphManager graphManager(&addC);
        graphManager.PrepareToPlay(48000, 7);
        const auto a = std::vector<double>{3,7,11,15,19};
        for(size_t i=0; i < a.size(); i++)
        {
            const auto output = graphManager.out();
            for( const auto eachSample : output ) assert(eachSample==a[i]);
        }
    }
    
    // replace right Add with multiply
    //    ^
    //    |
    //    +    // addB
    // ^     ^
    // |     |
    //   ->
    // +     * // addA, multiply
    //    <-
    // ^     ^
    // |     |
    // constant
    
    {
        // constant feeds into left and left inputs
        Constant one(1);
        Add addA;
        Multiply multiply(&one, &addA);
        addA.SetInputs(&one, &multiply);
        Add addB(&addA, &multiply);
        
        GraphManager graphManager(&addB);
        graphManager.PrepareToPlay(48000, 7);
        const auto a = std::vector<double>{1,3,5,7,9};
        for(size_t i=0; i < a.size(); i++)
        {
            const auto output = graphManager.out();
            for( const auto eachSample : output ) assert(eachSample==a[i]);
        }
    }
    {
        // constant feeds into right and right inputs
        Constant one (1);
        Add addA;
        Multiply multiply(&addA, &one);
        addA.SetInputs(&multiply, &one);
        Add addB(&addA, &multiply);
        
        GraphManager graphManager(&addB);
        graphManager.PrepareToPlay(48000, 7);
        const auto a = std::vector<double>{1,3,5,7,9};
        for(size_t i=0; i < a.size(); i++)
        {
            const auto output = graphManager.out();
            for( const auto eachSample : output ) assert(eachSample==a[i]);
        }
    }
    {
        // constant feeds into left and right inputs
        Constant one(1);
        Add addA;
        Multiply multiply(&addA, &one);
        addA.SetInputs(&one, &multiply);
        Add addB(&addA, &multiply);
        
        GraphManager graphManager(&addB);
        graphManager.PrepareToPlay(48000, 7);
        const auto a = std::vector<double>{1,3,5,7,9};
        for(size_t i=0; i < a.size(); i++)
        {
            const auto output = graphManager.out();
            for( const auto eachSample : output ) assert(eachSample==a[i]);
        }
    }
    {
        // constant feeds into right and left inputs
        Constant one(1);
        Add addA;
        Multiply multiply(&one, &addA);
        addA.SetInputs(&multiply, &one);
        Add addB(&addA, &multiply);
        
        GraphManager graphManager(&addB);
        graphManager.PrepareToPlay(48000, 7);
        const auto a = std::vector<double>{1,3,5,7,9};
        for(size_t i=0; i < a.size(); i++)
        {
            const auto output = graphManager.out();
            for( const auto eachSample : output ) assert(eachSample==a[i]);
        }
    }
}

#endif

