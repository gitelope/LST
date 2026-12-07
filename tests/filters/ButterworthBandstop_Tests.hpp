// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef ButterworthBandstop_Tests_hpp
#define ButterworthBandstop_Tests_hpp

#include "../helper_functions.hpp"
#include <LST/GraphManager.hpp>
#include <LST/filters/Butterworth/ButterworthBandstop.hpp>
#include <LST/math/Constant.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/TabPlay.hpp>

void TestButterworthBandstop (TestLog & log, const double threshold)
{
    {
        const auto description = "ButterworthBandstop - impulse response: 2nd-order (1st-order prototype), 1/4 Nyquist, 3/4 Nyquist";
        const int prototypeOrder {1};
        const double sampleRate {48000};
        const double lowCutoff  {0.25 * sampleRate / 2};
        const double highCutoff {0.75 * sampleRate / 2};

        // x(n)
        const Buffer in {1,0,0,0};
        LookupTable table {in, InterpolationStrategy::linear};
        TabPlay inputTable {table, false};
        ButterworthBandstop BSF {inputTable, prototypeOrder, lowCutoff, highCutoff};
        GraphManager graphManager {BSF};

        graphManager.PrepareToPlay (sampleRate, in.size());

        // correct h(n)
        const Buffer correctOutput {0.5, 0, 0.5, 0};

        // actual h(n)
        auto out = graphManager.out();
        log.Record (areEqual (out, correctOutput, threshold), description);
    }
    {
        const auto description = "ButterworthBandstop - impulse response: 4th-order (2nd-order prototype), 1/4 Nyquist, 3/4 Nyquist";
        const int prototypeOrder {2};
        const double sampleRate {48000};
        const double lowCutoff  {0.25 * sampleRate / 2};
        const double highCutoff {0.75 * sampleRate / 2};

        // x(n)
        const Buffer in {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
        LookupTable table {in, InterpolationStrategy::linear};
        TabPlay inputTable {table, false};
        ButterworthBandstop BSF {inputTable, prototypeOrder, lowCutoff, highCutoff};
        GraphManager graphManager {BSF};

        graphManager.PrepareToPlay (sampleRate, in.size());

        // correct h(n)
        const Buffer correctOutput
        {
            0.292893218813453,  0,  0.585786437626905,  0,
            0.242640687119285,  0, -0.100505063388335,  0,
            -0.041630560342616, 0,  0.017243942703103,  0,
            0.007142674936410,  0, -0.002958592830283,  0,
            -0.001225489275843, 0,  0.000507614278597,  0,
        };

        // actual h(n)
        auto out = graphManager.out();
        log.Record (areEqual (out, correctOutput, threshold), description);
    }
    {
        const auto description = "ButterworthBandstop - coefficients: 2nd-order (1st-order prototype), 1/11 Nyquist, 3/13 Nyquist";
        // coefficients: 2nd-order (1st-order prototype), 1/11 Nyquist, 3/13 Nyquist
        const int order {1};
        const double sampleRate {48000}; // arbitrary choice
        const double lowCutoff  {sampleRate / 2 / 11};
        const double highCutoff {3./13 * sampleRate / 2};

        Constant input {1}; // value will not be used
        ButterworthBandstop BSF {input, order, lowCutoff, highCutoff};
        GraphManager graphManager {BSF};

        // triggers computation of cascade section coefficients
        graphManager.PrepareToPlay (sampleRate, 1);

        const auto coefficients = BSF.coefficients();
        const std::vector<Buffer> referenceCoefficients
        {
            // second-order section
            {
                0.817463755675321, -1.465848653850330, 0.817463755675321,
                1,                 -1.465848653850330, 0.634927511350642
            }
        };

        log.Record (areEqual (coefficients, referenceCoefficients, threshold), description);
    }
    {
        const auto description = "ButterworthBandstop - coefficients: 4th-order (2nd-order prototype), 19/23, Nyquist, 21/23 Nyquist";
        const int order {2};
        const double sampleRate {48000};
        const double lowCutoff  {19./23 * sampleRate / 2};
        const double highCutoff {21./23 * sampleRate / 2};

        Constant input {1}; // value will not be used
        ButterworthBandstop BSF {input, order, lowCutoff, highCutoff};
        GraphManager graphManager {BSF};

        // triggers computation of cascade section coefficients
        graphManager.PrepareToPlay (sampleRate, 1);

        const auto coefficients = BSF.coefficients();
        const std::vector<Buffer> referenceCoefficients
        {
            // 2nd-order section 1
            {
                0.559631508537698, 1.036252399386511, 0.559631508537698,
                1,                 1.780294938343174, 0.863305556032058
            },
            // 2nd-order section 2
            {
                1.472787507116428, 2.727115190536257, 1.472787507116428,
                1,                 1.568721774686552, 0.787181598383150
            }
        };

        log.Record (areEqual (coefficients, referenceCoefficients, threshold), description);
    }
    {
        const auto description = "ButterworthBandstop - coefficients: 6th-order (3rd-order prototype), 7/17 Nyquist, 11/17 Nyquist";
        const int order {3};
        const double sampleRate {48000}; // arbitrary choice
        const double lowCutoff  {7./17  * sampleRate / 2};
        const double highCutoff {11./17 * sampleRate / 2};

        Constant input {1}; // value will not be used
        ButterworthBandstop BSF {input, order, lowCutoff, highCutoff};
        GraphManager graphManager {BSF};

        // triggers computation of cascade section coefficients
        graphManager.PrepareToPlay (sampleRate, 1);

        const auto coefficients = BSF.coefficients();
        const std::vector<Buffer> referenceCoefficients
        {
            // 2nd-order section 1
            {
                0.720771596086176,  0.142641058085127,  0.720771596086176,
                1,                  0.142641058085127,  0.441543192172351
            },
            // 2nd-order section 2
            {
                0.560419941554540,  0.110907385736919,  0.560419941554540,
                1,                  0.702516504299441,  0.712449001671602
            },
            // 2nd-order section 3
            {
                1.160583147567725,  0.229679983317536,  1.160583147567725,
                1,                 -0.395216693116465,  0.696269618701449
            }
        };

        log.Record (areEqual (coefficients, referenceCoefficients, threshold), description);
    }
    {
        const auto description = "ButterworthBandstop - coefficients: 14th-order (7th-order prototype), 2/10 Nyquist, 3/10 Nyquist";
        const int order {7};
        const double sampleRate {48000}; // arbitrary choice
        const double lowCutoff {2./10 * sampleRate / 2};
        const double highCutoff {3./10 * sampleRate / 2};

        Constant input {1}; // value will not be used
        ButterworthBandstop BSF {input, order, lowCutoff, highCutoff};
        GraphManager graphManager {BSF};

        // triggers computation of cascade section coefficients
        graphManager.PrepareToPlay (sampleRate, 1);

        const auto coefficients = BSF.coefficients();
        const std::vector<Buffer> referenceCoefficients
        {
            // second-order section 1
            {
                0.863271264002681, -1.236067977499790, 0.863271264002681,
                1,                 -1.236067977499790, 0.726542528005361
            },
            // second-order section 2
            {
                0.891884535159169, -1.277037658390204, 0.891884535159169,
                1,                 -1.137265278374921, 0.923541450333621
            },
            // second-order section 3
            {
                1.023410602065629, -1.465362193549369, 1.023410602065629,
                1,                 -1.568725251834481, 0.943458145846146
            },
            // second-order section 4
            {
                0.849644119922524, -1.216556061460609, 0.849644119922524,
                1,                 -1.113235093627698, 0.802609207677959
            },
            // second-order section 5
            {
                0.962682078517201, -1.378408548259468, 0.962682078517201,
                1,                 -1.460384331377059, 0.843388373916812
            },
            // second-order section 6
            {
                0.841364346956117, -1.204700735502821, 0.841364346956117,
                1,                 -1.151572171413922, 0.735857258001133
            },
            // second-order section 7
            {
                0.906951360218469, -1.298610969995690, 0.906951360218469,
                1,                 -1.345466026570393, 0.767047663862236
            }
        };
        log.Record (areEqual (coefficients, referenceCoefficients, threshold), description);
    }
}

#endif
