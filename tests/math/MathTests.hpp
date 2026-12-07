// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef MathTests_hpp
#define MathTests_hpp

#include "Add_Tests.hpp"
#include "AddConstant_Tests.hpp"
#include "Constant_Tests.hpp"
#include "Cosine_Tests.hpp"
#include "Exponential_Tests.hpp"
#include "Gain_Tests.hpp"
#include "Mixer_Tests.hpp"
#include "Multiply_Tests.hpp"
#include "Sine_Tests.hpp"
#include "SquareRoot_Tests.hpp"
#include "Subtract_Tests.hpp"
#include "VariableMixer_Tests.hpp"

void TestMath (TestLog & log)
{
    TestAdd (log, 0);
    TestAddConstant (log, 0);
    TestConstant (log, 0);
    TestCosine (log, 1e-15);
    TestExponential (log, 0);
    TestGain (log, 0);
    TestMixer (log, 0);
    TestMultiply (log, 0);
    TestSine (log, 1e-15);
    TestSquareRoot (log, 0);
    TestSubtract (log, 0);
    TestVariableMixer (log, 0);

    // TestWhiteNoise(); // can test using a constant seed
}

#endif
