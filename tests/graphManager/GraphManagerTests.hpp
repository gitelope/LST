
#ifndef GraphManagerTests_hpp
#define GraphManagerTests_hpp

#include "lst/GraphManager.hpp"
#include "lst/SquareRoot.hpp"
#include "lst/DummySource.hpp"
#include "helper_functions.hpp"

void RunTest_ParentAnd2Children (TestLog &, double threshold); // downmix
void RunTest_UpmixDownmix (TestLog &, double threshold); // upmix, then downmix
//void RunTest_DiamondWithCycle (TestLog &, double threshold);
void RunTest_Cycle (TestLog &, double threshold);

// use random doubles?

void TestGraphManager (TestLog & log)
{
    RunTest_ParentAnd2Children (log, 0);
    RunTest_UpmixDownmix (log, 0);
    //RunTest_DiamondWithCycle (log, 1e-13);
    RunTest_Cycle (log, 0);
}

void RunTest_ParentAnd2Children (TestLog & log, const double threshold)
{
    
    //[a+b]
    //  ^
    //  |
    //  +
    // ^ ^
    // | |
    // a b

    // why not just use random doubles?
    const double a = 6;
    const double b = 8;
    const double c = a+b;

    const double sampleRate = 48000;
    const size_t framesPerBuffer = 4;

    const std::vector<double> correctOutput
    (framesPerBuffer, c);

    lst::Constant A(a);
    lst::Constant B(b);
    lst::Add sum(A,B);

    lst::GraphManager graphManager(sum);
    graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

    const auto output = graphManager.out();

    log.Record(areEqual(output,correctOutput,threshold), "GraphManager - 1 parent, 2 children");
}


void RunTest_UpmixDownmix (TestLog & log, const double threshold)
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
    const double a = 9;
    const double correctAnswer = 2 * sqrt(a);
    const unsigned int buffers = 3;
    const size_t framesPerBuffer = 5;
    const double sampleRate = 48000;

    const std::vector<double> correctOutput(framesPerBuffer*buffers, correctAnswer);

    lst::Constant constant(a);
    lst::SquareRoot sqrt1(constant);
    lst::SquareRoot sqrt2(constant);
    lst::Add sum(sqrt1,sqrt2);
    
    lst::GraphManager graphManager(sum);
    graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

    auto output = graphManager.out();
    unsigned int i = buffers;
    while(--i)
    {
        const auto newOutput = graphManager.out();
        output.insert(std::end(output),std::begin(newOutput),std::end(newOutput));
    }

    log.Record(areEqual(output,correctOutput,threshold), "GraphManager - upmix plus downmix (diamond)");
}

void RunTest_Cycle (TestLog & log, const double threshold)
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

    const double sampleRate = 48000;
    const size_t framesPerBuffer = 4;

    lst::Constant one(1);
    
    // don't have both inputs constructed yet:
    lst::DummySource dummyInput;
    lst::Add add(dummyInput, dummyInput);
    
    lst::Gain times2(2.,add);
    
    // set inputs once they have *both* been constructed
    add.SetInputs(one,times2);
    
    lst::GraphManager graphManager(times2);
    graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

    const std::vector<double> correctOutput
    {2,2,2,2, 6,6,6,6, 14,14,14,14};

    auto output = graphManager.out();
    unsigned int buffers = 3;
    while(--buffers)
    {
        const auto newOutput = graphManager.out();
        output.insert(std::end(output),std::begin(newOutput),std::end(newOutput));
    }

    log.Record(areEqual(output,correctOutput,threshold), "GraphManager - simple cycle");
}

#endif

/*
// not sure this is useful, but at the very least, the asserts must be replaced if it is used.
void RunTest_DiamondWithCycle (TestLog & log, const double threshold)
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
        lst::Constant one(1);
        lst::Add addA;
        lst::Add addB(one, addA);
        addA.SetInputs(one, addB);
        lst::Add addC(addA, addB);

        lst::GraphManager graphManager(addC);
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
        lst::Constant one(1);
        lst::Add addA;
        lst::Add addB(addA, one);
        addA.SetInputs(one, addB);
        lst::Add addC(addA, addB);
        
        lst::GraphManager graphManager(addC);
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
        lst::Constant one(1);
        lst::Add addA;
        lst::Add addB(one, addA);
        addA.SetInputs(addB, one);
        lst::Add addC(addA, addB);
        
        lst::GraphManager graphManager(addC);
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
        lst::Constant one(1);
        lst::Add addA;
        lst::Add addB(addA, one);
        addA.SetInputs(addB, one);
        lst::Add addC(addA, addB);
        
        lst::GraphManager graphManager(addC);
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
        lst::Constant one(1);
        lst::Add addA;
        lst::Multiply multiply(one, addA);
        addA.SetInputs(one, multiply);
        lst::Add addB(addA, multiply);
        
        lst::GraphManager graphManager(addB);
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
        lst::Constant one (1);
        lst::Add addA;
        lst::Multiply multiply(addA, one);
        addA.SetInputs(multiply, one);
        lst::Add addB(addA, multiply);
        
        lst::GraphManager graphManager(addB);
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
        lst::Constant one(1);
        lst::Add addA;
        lst::Multiply multiply(addA, one);
        addA.SetInputs(one, multiply);
        lst::Add addB(addA, multiply);
        
        lst::GraphManager graphManager(addB);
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
        lst::Constant one(1);
        lst::Add addA;
        lst::Multiply multiply(one, addA);
        addA.SetInputs(multiply, one);
        lst::Add addB(addA, multiply);
        
        lst::GraphManager graphManager(addB);
        graphManager.PrepareToPlay(48000, 7);
        const auto a = std::vector<double>{1,3,5,7,9};
        for(size_t i=0; i < a.size(); i++)
        {
            const auto output = graphManager.out();
            for( const auto eachSample : output ) assert(eachSample==a[i]);
        }
    }
}
*/
