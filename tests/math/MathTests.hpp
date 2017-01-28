
#ifndef MathTests_hpp
#define MathTests_hpp

#include "Source.h"

#include "Add_Tests.hpp"
#include "Constant_Tests.hpp"
#include "Gain_Tests.hpp"
#include "Multiply_Tests.hpp"
#include "Mixer_Tests.hpp"
#include "VariableMixer_Tests.hpp"
#include "Subtract_Tests.hpp"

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

#endif
