// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef ButterworthHighpass_Tests_hpp
#define ButterworthHighpass_Tests_hpp

#include "../helper_functions.hpp"
#include <LST/GraphManager.hpp>
#include <LST/filters/Butterworth/ButterworthHighpass.hpp>
#include <LST/math/Constant.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/TabPlay.hpp>

void TestButterworthHighpass (TestLog & log, const double threshold)
{
    {
        // impulse response: first order, half Nyquist
        const int order {1};
        const double sampleRate {48000};
        const double cutoff {sampleRate / 2 / 2};

        // x(n)
        const Buffer in {1, 0, 0, 0};
        LookupTable table {in, InterpolationStrategy::linear};
        TabPlay inputTable {table, false};
        ButterworthHighpass HPF {inputTable, order, cutoff};
        GraphManager graphManager {HPF};

        graphManager.PrepareToPlay (sampleRate, in.size());

        // correct h(n)
        const Buffer correctOutput {0.5, -0.5, 0, 0};

        // actual h(n)
        auto out = graphManager.out();
        log.Record (areEqual (out, correctOutput, threshold), "ButterworthHighpass - impulse response: 1st-order, half Nyquist");
    }
    {
        // impulse response: 5th order, 7/13 Nyquist
        const int order {5};
        const double sampleRate {48000};
        const double cutoff {7./13 * sampleRate / 2};

        // x(n)
        const Buffer in {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
        LookupTable table {in, InterpolationStrategy::linear};
        TabPlay inputTable {table, false};
        ButterworthHighpass HPF {inputTable, order, cutoff};
        GraphManager graphManager {HPF};

        graphManager.PrepareToPlay (sampleRate, in.size());

        // correct h(n)
        const Buffer correctOutput
        {
            0.038550147569857, -0.207348447799588,  0.437664872045673, -0.414547943814815,
            0.075309902873486,  0.171888607256191, -0.089194765425557, -0.068849762788659,
            0.061158575132697,  0.024446784675927, -0.036972535565566, -0.006058994130863,
            0.020721677078149, -0.000616886251837, -0.010876798841973,  0.002334444709688,
            0.005339137748709, -0.002223414096066, -0.002422186884984,  0.001626362906973
        };

        // actual h(n)
        auto out = graphManager.out();
        log.Record (areEqual (out, correctOutput, threshold), "ButterworthHighpass - impulse response: 5th-order, 7/13 Nyquist");
    }
    {
        // coefficients: 1st-order, 1/11 Nyquist
        const int order {1};
        const double sampleRate {48000}; // arbitrary choice
        const double cutoff {sampleRate / 2 / 11}; // it's this ratio that's important

        Constant input {1}; // value will not be used
        ButterworthHighpass HPF {input, order, cutoff};
        GraphManager graphManager {HPF};

        // triggers computation of cascade section coefficients
        graphManager.PrepareToPlay (sampleRate, 1);

        const auto coefficients = HPF.coefficients();
        const std::vector<Buffer> referenceCoefficients
        {
            // first-order section
            {
                0.874295311644019, -0.874295311644019,
                1.,                -0.748590623288039

            }
        };

        log.Record (areEqual (coefficients, referenceCoefficients, threshold), "ButterworthHighpass - coefficients: 1st-order, 1/11 Nyquist");
    }
    {
        // coefficients: 2nd-order, 21/23 Nyquist
        const int order {2};
        const double sampleRate {48000}; // arbitrary choice
        const double cutoff {21./23 * sampleRate / 2}; // it's this ratio that's important

        Constant input {1}; // value will not be used
        ButterworthHighpass HPF {input, order, cutoff};
        GraphManager graphManager {HPF};

        // triggers computation of cascade section coefficients
        graphManager.PrepareToPlay (sampleRate, 1);

        const auto coefficients = HPF.coefficients();
        const std::vector<Buffer> referenceCoefficients
        {
            // 2nd-order section
            {
                0.015570829382143, -0.031141658764286, 0.015570829382143,
                1.,                 1.617294929961796, 0.679578247490369
            }
        };

        log.Record (areEqual (coefficients, referenceCoefficients, threshold), "ButterworthHighpass - coefficients: 2nd-order, 21/23 Nyquist");
    }
    {
        // coefficients: 3rd-order, 11/17 Nyquist
        const int order {3};
        const double sampleRate {48000}; // arbitrary choice
        const double cutoff {11./17 * sampleRate / 2}; // it's this ratio that's important

        Constant input {1}; // value will not be used
        ButterworthHighpass HPF {input, order, cutoff};
        GraphManager graphManager {HPF};

        // triggers computation of cascade section coefficients
        graphManager.PrepareToPlay (sampleRate, 1);

        const auto coefficients = HPF.coefficients();
        const std::vector<Buffer> referenceCoefficients
        {
            // 1st-order section
            {
                0.382401068601896, -0.382401068601896,
                1.,                 0.235197862796208
            },
            // 2nd-order section
            {
                0.191444001061523, -0.382888002123047, 0.191444001061523,
                1.,                 0.615838639716813, 0.381614643962906
            }
        };

        log.Record (areEqual (coefficients, referenceCoefficients, threshold), "ButterworthHighpass - coefficients: 3rd-order, 11/17 Nyquist");
    }
    {
        // coefficients: 7th-order, 1/5 Nyquist
        const int order {7};
        const double sampleRate {48000}; // arbitrary choice
        const double cutoff {sampleRate / 2 / 5}; // it's this ratio that's important

        Constant input {1}; // value will not be used
        ButterworthHighpass HPF {input, order, cutoff};
        GraphManager graphManager {HPF};

        // triggers computation of cascade section coefficients
        graphManager.PrepareToPlay (sampleRate, 1);

        const auto coefficients = HPF.coefficients();
        const std::vector<Buffer> referenceCoefficients
        {
            // first-order section
            {
                0.754762724747214, -0.754762724747214,
                1.,                -0.509525449494429
            },
            // second-order section 1
            {
                0.799887582178193, -1.599775164356386, 0.799887582178193,
                1.,                -1.430882406486711, 0.768667922226061
            },
            // second-order section 2
            {
                0.661926810422820, -1.323853620845641, 0.661926810422820,
                1.,                -1.184090675388034, 0.463616566303247
            },
            // second-order section 3
            {
                0.591345818080983, -1.182691636161967, 0.591345818080983,
                1.,                -1.057831557951442, 0.307551714372491
            }
        };

        log.Record (areEqual (coefficients, referenceCoefficients, threshold), "ButterworthHighpass - coefficients: 7th-order, 1/5 Nyquist");
    }
}

#endif
