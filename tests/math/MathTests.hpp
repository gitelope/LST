
#ifndef MathTests_hpp
#define MathTests_hpp

#include "Add_Tests.hpp"
#include "Constant_Tests.hpp"
#include "Gain_Tests.hpp"
#include "Multiply_Tests.hpp"
#include "Mixer_Tests.hpp"
#include "VariableMixer_Tests.hpp"
#include "Subtract_Tests.hpp"
#include "Sine_Tests.hpp"
#include "Cosine_Tests.hpp"
#include "SquareRoot_Tests.hpp"

void TestMath()
{
    TestConstant();
    TestAdd();
    TestSubtract();
    TestMultiply();
    TestGain();
    TestMixer();
    TestVariableMixer();
    TestSine();
    TestCosine();
    TestSquareRoot();

    // TestWhiteNoise(); // stochastic process won't yield deterministic answer

    cout << "passed - simple mathematical operations" << endl;
}

#endif
