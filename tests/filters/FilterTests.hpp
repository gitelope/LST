
#ifndef FilterTests_hpp
#define FilterTests_hpp

#include "LowpassFilter_Tests.hpp"
#include "VariableLowpassFilter_Tests.hpp"
#include "VariableHighpassFilter_Tests.hpp"
#include "FilterCascade_Tests.hpp"
#include "ButterworthLowpass_Tests.hpp"
#include "ButterworthHighpass_Tests.hpp"
#include "ButterworthBandpass_Tests.hpp"
#include "ButterworthBandstop_Tests.hpp"
#include "BilinearTransformUtilities_Tests.hpp"
#include "ButterworthUtilities_Tests.hpp"
#include "StateVariableFilter_Tests.hpp"
#include "VariableLowpassFirstOrder_Tests.hpp"
#include "VariableHighpassFirstOrder_Tests.hpp"

void TestFilters (TestLog & log)
{
    // needs tests for VLPF and VHPF
    TestLowpassFilter (log, 0);
    TestVariableLowpassFilter (log, 0);
    TestVariableHighpassFilter (log, 0);
    TestFilterCascade (log, 0);
    TestButterworthLowpass (log, 1e-15);
    TestButterworthHighpass (log, 1e-15);
    TestButterworthBandpass (log, 1e-15);
    TestButterworthBandstop (log, 1e-15);
    TestBilinearTransformUtilities (log, 1e-11);
    TestButterworthUtilities (log, 1e-11);
    TestStateVariableFilter (log, 1e-14);
    TestVariableLowpassFirstOrder (log, 1e-15);
    TestVariableHighpassFirstOrder (log, 1e-15);
}

#endif
