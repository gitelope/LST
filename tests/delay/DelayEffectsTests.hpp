
#ifndef TestDelayEffects_hpp
#define TestDelayEffects_hpp

#include "Delay_Tests.hpp"
#include "MultiTapDelay_Tests.hpp"

void TestDelayEffects()
{
    TestDelay();
    TestMultiTapDelay();
    std::cout << "passed - delay effects" << endl;
}

#endif
