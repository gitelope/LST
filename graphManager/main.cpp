
#include "Add.h"
#include "Multiply.h"
#include "Constant.h"
#include "Gain.h"
#include "SquareRoot.hpp"
#include "GraphManager.hpp"

#include <iostream>
#include <cassert>

void RunTest_ParentAnd2Children();
void RunTest_Cycle();
void RunTest_UpmixingDiamond(); // up followed by down
void RunTest_DiamondWithCycle();

int main(int argc, const char * argv[])
{
    RunTest_ParentAnd2Children();
    RunTest_Cycle();
    RunTest_UpmixingDiamond();
    RunTest_DiamondWithCycle();
    std::cout << "All tests passed." <<std::endl;
    return 0;
}

void RunTest_ParentAnd2Children()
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
    SharedSource a = std::make_shared<Constant>(6);
    SharedSource b = std::make_shared<Constant>(8);
    SharedSource add = std::make_shared<Add>(a,b);

    auto childrenA = a->children();
    auto childrenB = b->children();
    auto childrenOfAdd = add->children();
    assert(childrenA.size()==0);
    assert(childrenB.size()==0);
    assert(childrenOfAdd.size()==2);

    GraphManager gm;
    gm.Schedule(add);
    gm.PrepareToPlay(sampleRate, framesPerBuffer);
    gm.Render(0);
    auto const & output = gm.out();
    for( const auto eachSample : output )
    {
        assert(eachSample==14);
    }
}

void RunTest_Cycle()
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
    SharedSource one = std::make_shared<Constant>(1);  // 0
    auto add = std::make_shared<Add>(); // 1
    auto addUpcast = SharedSource(add);
    SharedSource times2 = std::make_shared<Gain>(2.,addUpcast); // 2
    add->SetInputs(one,times2);

    GraphManager gm;
    gm.Schedule(times2);
    gm.PrepareToPlay(sampleRate, framesPerBuffer);
    {
        gm.Render(0);
        auto const & output = gm.out();
        for( const auto eachSample : output ) assert(eachSample==2);
    }
    {
        gm.Render(0);
        auto const & output = gm.out();
        for( const auto eachSample : output ) assert(eachSample==6);
    }
    {
        gm.Render(0);
        auto const & output = gm.out();
        for( const auto eachSample : output ) assert(eachSample==14);
    }
}

void RunTest_UpmixingDiamond()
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
    SharedSource nine = std::make_shared<Constant>(9);
    SharedSource sqrtA = std::make_shared<SquareRoot>(nine);
    SharedSource sqrtB = std::make_shared<SquareRoot>(nine);
    SharedSource add = std::make_shared<Add>(sqrtA,sqrtB);

    GraphManager gm;
    gm.Schedule(add);
    gm.PrepareToPlay(48000, 7);
    {
        gm.Render(0);
        auto const & output = gm.out();
        for( const auto eachSample : output ) assert(eachSample==6); // root(9) + root(9)
    }
    {
        gm.Render(0);
        auto const & output = gm.out();
        for( const auto eachSample : output ) assert(eachSample==6); // root(9) + root(9)
    }
}

void RunTest_DiamondWithCycle()
{
    //    ^
    //    |
    //    +
    // ^     ^
    // |     |
    //   ->
    // +     +
    //    <-
    // ^     ^
    // |     |
    // constant

    {
        // constant feeds into left and left inputs
        SharedSource one = std::make_shared<Constant>(1);
        auto addA_Derived = std::make_shared<Add>();
        SharedSource addA = SharedSource(addA_Derived);
        SharedSource addB = std::make_shared<Add>(one,addA);
        addA_Derived->SetInputs(one, addB);
        SharedSource addC = std::make_shared<Add>(addA,addB);
        
        GraphManager gm;
        gm.Schedule(addC);
        gm.PrepareToPlay(48000, 7);
        const auto a = std::vector<double>{3,7,11,15,19};
        for(size_t i=0; i < a.size(); i++)
        {
            gm.Render(0);
            auto const & output = gm.out();
            for( const auto eachSample : output ) assert(eachSample==a[i]);
        }
    }
    {
        // constant feeds into left and right inputs
        SharedSource one = std::make_shared<Constant>(1);
        auto addA_Derived = std::make_shared<Add>();
        SharedSource addA = SharedSource(addA_Derived);
        SharedSource addB = std::make_shared<Add>(addA,one);
        addA_Derived->SetInputs(one, addB);
        SharedSource addC = std::make_shared<Add>(addA,addB);
        
        GraphManager gm;
        gm.Schedule(addC);
        gm.PrepareToPlay(48000, 7);
        const auto a = std::vector<double>{3,7,11,15,19};
        for(size_t i=0; i < a.size(); i++)
        {
            gm.Render(0);
            auto const & output = gm.out();
            for( const auto eachSample : output ) assert(eachSample==a[i]);
        }
    }
    {
        // constant feeds into right and left inputs
        SharedSource one = std::make_shared<Constant>(1);
        auto addA_Derived = std::make_shared<Add>();
        SharedSource addA = SharedSource(addA_Derived);
        SharedSource addB = std::make_shared<Add>(one,addA);
        addA_Derived->SetInputs(addB, one);
        SharedSource addC = std::make_shared<Add>(addA,addB);
        
        GraphManager gm;
        gm.Schedule(addC);
        gm.PrepareToPlay(48000, 7);
        const auto a = std::vector<double>{3,7,11,15,19};
        for(size_t i=0; i < a.size(); i++)
        {
            gm.Render(0);
            auto const & output = gm.out();
            for( const auto eachSample : output ) assert(eachSample==a[i]);
        }
    }
    {
        // constant feeds into right and right inputs
        SharedSource one = std::make_shared<Constant>(1);
        auto addA_Derived = std::make_shared<Add>();
        SharedSource addA = SharedSource(addA_Derived);
        SharedSource addB = std::make_shared<Add>(addA,one);
        addA_Derived->SetInputs(addB,one);
        SharedSource addC = std::make_shared<Add>(addA,addB);
        
        GraphManager gm;
        gm.Schedule(addC);
        gm.PrepareToPlay(48000, 7);
        const auto a = std::vector<double>{3,7,11,15,19};
        for(size_t i=0; i < a.size(); i++)
        {
            gm.Render(0);
            auto const & output = gm.out();
            for( const auto eachSample : output ) assert(eachSample==a[i]);
        }
    }
    
    // replace right Add with multiply
    //    ^
    //    |
    //    +
    // ^     ^
    // |     |
    //   ->
    // +     *
    //    <-
    // ^     ^
    // |     |
    // constant
    
    {
        // constant feeds into left and left inputs
        SharedSource one = std::make_shared<Constant>(1);
        auto addA_Derived = std::make_shared<Add>();
        SharedSource addA = SharedSource(addA_Derived);
        SharedSource multiply = std::make_shared<Multiply>(one,addA);
        addA_Derived->SetInputs(one,multiply);
        SharedSource addB = std::make_shared<Add>(addA,multiply);
        
        GraphManager gm;
        gm.Schedule(addB);
        gm.PrepareToPlay(48000, 7);
        const auto a = std::vector<double>{1,3,5,7,9};
        for(size_t i=0; i < a.size(); i++)
        {
            gm.Render(0);
            auto const & output = gm.out();
            for( const auto eachSample : output ) assert(eachSample==a[i]);
        }
    }
    {
        // constant feeds into right and right inputs
        SharedSource one = std::make_shared<Constant>(1);
        auto addA_Derived = std::make_shared<Add>();
        SharedSource addA = SharedSource(addA_Derived);
        SharedSource multiply = std::make_shared<Multiply>(addA,one);
        addA_Derived->SetInputs(multiply,one);
        SharedSource addB = std::make_shared<Add>(addA,multiply);
        
        GraphManager gm;
        gm.Schedule(addB);
        gm.PrepareToPlay(48000, 7);
        const auto a = std::vector<double>{1,3,5,7,9};
        for(size_t i=0; i < a.size(); i++)
        {
            gm.Render(0);
            auto const & output = gm.out();
            for( const auto eachSample : output ) assert(eachSample==a[i]);
        }
    }
    {
        // constant feeds into left and right inputs
        SharedSource one = std::make_shared<Constant>(1);
        auto addA_Derived = std::make_shared<Add>();
        SharedSource addA = SharedSource(addA_Derived);
        SharedSource multiply = std::make_shared<Multiply>(addA,one);
        addA_Derived->SetInputs(one,multiply);
        SharedSource addB = std::make_shared<Add>(addA,multiply);
        
        GraphManager gm;
        gm.Schedule(addB);
        gm.PrepareToPlay(48000, 7);
        const auto a = std::vector<double>{1,3,5,7,9};
        for(size_t i=0; i < a.size(); i++)
        {
            gm.Render(0);
            auto const & output = gm.out();
            for( const auto eachSample : output ) assert(eachSample==a[i]);
        }
    }
    {
        // constant feeds into right and left inputs
        SharedSource one = std::make_shared<Constant>(1);
        auto addA_Derived = std::make_shared<Add>();
        SharedSource addA = SharedSource(addA_Derived);
        SharedSource multiply = std::make_shared<Multiply>(one,addA);
        addA_Derived->SetInputs(multiply,one);
        SharedSource addB = std::make_shared<Add>(addA,multiply);
        
        GraphManager gm;
        gm.Schedule(addB);
        gm.PrepareToPlay(48000, 7);
        const auto a = std::vector<double>{1,3,5,7,9};
        for(size_t i=0; i < a.size(); i++)
        {
            gm.Render(0);
            auto const & output = gm.out();
            for( const auto eachSample : output ) assert(eachSample==a[i]);
        }
    }
}
