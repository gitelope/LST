// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef VariableBandpassSecondOrder_Tests_hpp
#define VariableBandpassSecondOrder_Tests_hpp

#include "../helper_functions.hpp"
#include <LST/GraphManager.hpp>
#include <LST/filters/VariableBandpassSecondOrder.hpp>
#include <LST/math/Constant.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/TabPlay.hpp>

void TestVariableBandpassSecondOrder (TestLog & log, const double threshold)
{
    {
        const auto message = "VariableBandpassSecondOrder - fixed cutoffs, f_low = 1/4 Nyquist, f_high = 3/4 Nyquist";

        const double sampleRate {48000};

        Constant lowCutoff {sampleRate / 8.};
        Constant highCutoff {3./8. * sampleRate};

        const Buffer impulse {1,0,0,0};
        const int framesPerBuffer = impulse.size();

        const Buffer correctOutput
        {
            0.5,
            0,
            -0.5,
            0
        };

        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay inputTable {table, false};
        VariableBandpassSecondOrder filter {inputTable, lowCutoff, highCutoff};
        GraphManager graphManager {filter};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        auto out = graphManager.out();
        log.Record (areEqual (out, correctOutput, threshold), message);
    }
    {
        const auto message = "VariableBandpassSecondOrder - fixed cutoff";

        Constant lowCutoff  {4321};
        Constant highCutoff {5678};

        const double sampleRate {48000};

        const Buffer impulse
        {
            1,0,0,0,0,
            0,0,0,0,0,
            0,0,0,0,0,
            0,0,0,0,0
        };
        const int framesPerBuffer = impulse.size();

        const Buffer correctOutput
        {
            0.081768271301302,
            0.119610890884709,
            0.024802754598498,
            -0.063768589939751,
            -0.114027496821562,
            -0.113459694766809,
            -0.070589373075118,
            -0.008353473958201,
            0.046825942419837,
            0.075484515249371,
            0.071250802580400,
            0.041085865125452,
            0.000501843299740,
            -0.033632726796171,
            -0.049617834772673,
            -0.044448581738323,
            -0.023516023048839,
            0.002780300024524,
            0.023737325783375,
            0.032397417315179
        };

        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay inputTable {table, false};
        VariableBandpassSecondOrder filter {inputTable, lowCutoff, highCutoff};
        GraphManager graphManager {filter};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        auto out = graphManager.out();
        log.Record (areEqual (out, correctOutput, threshold), message);
    }
    {
        const auto message = "VariableBandpassSecondOrder - variable cutoff";

        double f_low_start  {100};
        double f_low_end    {1000};

        double f_high_start {2000};
        double f_high_end   {20000};

        const double sampleRate {48000};

        const Buffer impulse
        {
            1,0,0,0,0,
            0,0,0,0,0,
            0,0,0,0,0,
            0,0,0,0,0
        };

        LookupTable low_ramp {impulse.size(), InterpolationStrategy::linear};
        GenerateRampTable (low_ramp, f_low_start, f_low_end);
        TabPlay lowCutoff {low_ramp, false};

        LookupTable high_ramp {impulse.size(), InterpolationStrategy::linear};
        GenerateRampTable (high_ramp, f_high_start, f_high_end);
        TabPlay highCutoff {high_ramp, false};

        const int framesPerBuffer = impulse.size();

        // calculated using Direct Form I
        const Buffer correctOutput_DF_I
        {
            0.111110882132779,
            0.187273923564904,
            0.037927777976519,
            -0.042906950047135,
            -0.079806996285514,
            -0.092463917555962,
            -0.093620912445216,
            -0.090083909836213,
            -0.084872455075585,
            -0.079113988857718,
            -0.073190421342666,
            -0.067253327153297,
            -0.061395557972451,
            -0.055691535745366,
            -0.050203133494703,
            -0.044980167736602,
            -0.040060756812885,
            -0.035471951203329,
            -0.031230596930342,
            -0.027344382060598
        };

        // calculated using Direct Form II transposed
        const Buffer correctOutput_DF_II_transposed
        {
            0.111110882132779,
            0.197190386532533,
            0.134827733293658,
            0.079578412536471,
            0.038657439351185,
            0.013161981463568,
            0.000018646277172,
            -0.005251771100635,
            -0.006491393302967,
            -0.006127874195662,
            -0.005337990868895,
            -0.004548641007474,
            -0.003860079386754,
            -0.003272823676244,
            -0.002770668637218,
            -0.002339643309100,
            -0.001969176520861,
            -0.001650958656887,
            -0.001378168445539,
            -0.001145025649529
        };

        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay inputTable {table, false};
        VariableBandpassSecondOrder filter {inputTable, lowCutoff, highCutoff};
        GraphManager graphManager {filter};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        auto out = graphManager.out();
        log.Record (areEqual (out, correctOutput_DF_II_transposed, threshold), message);
    }
    {
        const auto message = "VariableBandpassSecondOrder - PrepareToPlay called again, same parameters";

        const double sampleRate {48000};

        Constant lowCutoff {sampleRate / 8.};
        Constant highCutoff {3./8. * sampleRate};

        const Buffer impulse {1,0,0,0};
        const int framesPerBuffer = impulse.size();

        const Buffer correctOutput
        {
            0.5,
            0,
            -0.5,
            0
        };

        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay inputTable {table, false};
        VariableBandpassSecondOrder filter {inputTable, lowCutoff, highCutoff};
        GraphManager graphManager {filter};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        auto out = graphManager.out();

        // PrepareToPlay called a second time with the same parameters
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        auto const & out2 = graphManager.out();

        log.Record (areEqual (out,  correctOutput, threshold) &&
                    areEqual (out2, correctOutput, threshold),
                    message);
    }
    {
        const auto message = "VariableBandpassSecondOrder - PrepareToPlay called again, new sample rate, same buffer size";

        const double sampleRate1 {48000};
        const double sampleRate2 {96000};

        Constant lowCutoff {4321};
        Constant highCutoff {5678};

        const Buffer impulse
        {
            1,0,0,0,0,
            0,0,0,0,0,
            0,0,0,0,0,
            0,0,0,0,0
        };
        const int framesPerBuffer = impulse.size();

        const Buffer correctOutput1
        {
            0.081768271301302,
            0.119610890884709,
            0.024802754598498,
            -0.063768589939751,
            -0.114027496821562,
            -0.113459694766809,
            -0.070589373075118,
            -0.008353473958201,
            0.046825942419837,
            0.075484515249371,
            0.071250802580400,
            0.041085865125452,
            0.000501843299740,
            -0.033632726796171,
            -0.049617834772673,
            -0.044448581738323,
            -0.023516023048839,
            0.002780300024524,
            0.023737325783375,
            0.032397417315179
        };
        const Buffer correctOutput2
        {
            0.042546308005492,
            0.077225508743738,
            0.058699246257711,
            0.035890406816523,
            0.011440054796392,
            -0.012071634048578,
            -0.032377729891430,
            -0.047724165966290,
            -0.057001178682699,
            -0.059799252476244,
            -0.056390409387977,
            -0.047643063552783,
            -0.034884592473367,
            -0.019729791349572,
            -0.003895236276845,
            0.010980715424683,
            0.023494800884697,
            0.032598912604047,
            0.037674493487891,
            0.038557726131202
        };

        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay inputTable {table, false};
        VariableBandpassSecondOrder filter {inputTable, lowCutoff, highCutoff};
        GraphManager graphManager {filter};

        graphManager.PrepareToPlay (sampleRate1, framesPerBuffer);
        auto out = graphManager.out();

        // PrepareToPlay called a second time new sample rate, same buffer size
        graphManager.PrepareToPlay (sampleRate2, framesPerBuffer);
        auto const & out2 = graphManager.out();

        log.Record (areEqual (out,  correctOutput1, threshold) &&
                    areEqual (out2, correctOutput2, threshold),
                    message);
    }
    {
        const auto message = "VariableBandpassSecondOrder - PrepareToPlay called again, new buffer size, same sample rate";

        const double sampleRate {48000};

        Constant lowCutoff {4321};
        Constant highCutoff {5678};

        const Buffer impulse
        {
            1,0,0,0,0,
            0,0,0,0,0,
            0,0,0,0,0,
            0,0,0,0,0
        };
        const int framesPerBuffer1 = 20;
        const int framesPerBuffer2 = 10;

        const Buffer correctOutput1
        {
            0.081768271301302,
            0.119610890884709,
            0.024802754598498,
            -0.063768589939751,
            -0.114027496821562,
            -0.113459694766809,
            -0.070589373075118,
            -0.008353473958201,
            0.046825942419837,
            0.075484515249371,
            0.071250802580400,
            0.041085865125452,
            0.000501843299740,
            -0.033632726796171,
            -0.049617834772673,
            -0.044448581738323,
            -0.023516023048839,
            0.002780300024524,
            0.023737325783375,
            0.032397417315179
        };
        const Buffer correctOutput2
        {
            0.081768271301302,
            0.119610890884709,
            0.024802754598498,
            -0.063768589939751,
            -0.114027496821562,
            -0.113459694766809,
            -0.070589373075118,
            -0.008353473958201,
            0.046825942419837,
            0.075484515249371
        };

        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay inputTable {table, false};
        VariableBandpassSecondOrder filter {inputTable, lowCutoff, highCutoff};
        GraphManager graphManager {filter};

        graphManager.PrepareToPlay (sampleRate, framesPerBuffer1);
        auto out = graphManager.out();

        // PrepareToPlay called a second time new buffer size, same sample rate
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer2);
        auto const & out2 = graphManager.out();

        log.Record (areEqual (out,  correctOutput1, threshold) &&
                    areEqual (out2, correctOutput2, threshold),
                    message);
    }
    {
        const auto message = "VariableBandpassSecondOrder - full buffer, partial buffer";

        Constant lowCutoff  {4321};
        Constant highCutoff {5678};

        const double sampleRate {48000};

        const Buffer impulse
        {
            1,0,0,0,0,
            0,0,0,0,0,
            0,0,0,0,0,
            0,0,0,0,0
        };
        const int fullBufferSize = 13;
        const int partialBufferSize = 7;

        const Buffer correctOutput1
        {
            0.081768271301302,
            0.119610890884709,
            0.024802754598498,
            -0.063768589939751,
            -0.114027496821562,
            -0.113459694766809,
            -0.070589373075118,
            -0.008353473958201,
            0.046825942419837,
            0.075484515249371,
            0.071250802580400,
            0.041085865125452,
            0.000501843299740
        };
        const Buffer correctOutput2
        {
            -0.033632726796171,
            -0.049617834772673,
            -0.044448581738323,
            -0.023516023048839,
            0.002780300024524,
            0.023737325783375,
            0.032397417315179
        };

        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay inputTable {table, false};
        VariableBandpassSecondOrder filter {inputTable, lowCutoff, highCutoff};
        GraphManager graphManager {filter};
        graphManager.PrepareToPlay (sampleRate, fullBufferSize);

        auto out = graphManager.out();
        auto const & out2 = graphManager.out(1, partialBufferSize);

        log.Record (areEqual (out,  correctOutput1, threshold) &&
                    areEqual (out2, correctOutput2, partialBufferSize, threshold),
                    message);
    }
    {
        const auto message = "VariableBandpassSecondOrder - partial buffer, full buffer";

        Constant lowCutoff  {4321};
        Constant highCutoff {5678};

        const double sampleRate {48000};

        const Buffer impulse
        {
            1,0,0,0,0,
            0,0,0,0,0,
            0,0,0,0,0,
            0,0,0,0,0
        };
        const int fullBufferSize = 13;
        const int partialBufferSize = 7;

        const Buffer correctOutput1
        {
            0.081768271301302,
            0.119610890884709,
            0.024802754598498,
            -0.063768589939751,
            -0.114027496821562,
            -0.113459694766809,
            -0.070589373075118
        };
        const Buffer correctOutput2
        {
            -0.008353473958201,
            0.046825942419837,
            0.075484515249371,
            0.071250802580400,
            0.041085865125452,
            0.000501843299740,
            -0.033632726796171,
            -0.049617834772673,
            -0.044448581738323,
            -0.023516023048839,
            0.002780300024524,
            0.023737325783375,
            0.032397417315179
        };

        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay inputTable {table, false};
        VariableBandpassSecondOrder filter {inputTable, lowCutoff, highCutoff};
        GraphManager graphManager {filter};
        graphManager.PrepareToPlay (sampleRate, fullBufferSize);

        auto out = graphManager.out(1, partialBufferSize);
        auto const & out2 = graphManager.out();

        log.Record (areEqual (out,  correctOutput1, partialBufferSize, threshold) &&
                    areEqual (out2, correctOutput2, threshold),
                    message);
    }
}
#endif
