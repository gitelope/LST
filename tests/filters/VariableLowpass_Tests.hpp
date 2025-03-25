
#ifndef VariableLowpass_Tests_hpp
#define VariableLowpass_Tests_hpp

#include <math/Constant.hpp>
#include <filters/state variable/VariableLowpass.hpp>
#include <GraphManager.hpp>
#include <sampling/LookupTable.hpp>
#include <sampling/table_lookup/TabPlay.hpp>
#include "../helper_functions.hpp"

void TestVariableLowpass (TestLog & log, const double threshold)
{
    {
        const auto message = "VariableLowpass - static cutoff, static Q";

        const double sampleRate {48000};

        const Buffer impulse {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay input {table, false};

        Constant cutoff {4000};
        Constant Q {1./sqrt(2.)}; // a Butterworth Q for flatest passband

        VariableLowpass LPF {input, cutoff, Q};
        GraphManager graphManager {LPF};

        graphManager.PrepareToPlay (sampleRate, impulse.size());

        // correct h(n)
        const Buffer correctOutput
        {
            0.049489956268677,
            0.162308865290477,
            0.233549623588625,
            0.221340215009241,
            0.171692625848531,
            0.113993079850999,
            0.063870173702844,
            0.027288133761667,
            0.004414880807843,
            -0.007383176569298,
            -0.011556264996378,
            -0.011261623490818,
            -0.008891555974914,
            -0.005999459231733,
            -0.003430564340674,
            -0.001524566132665,
            -0.000312473314931,
            0.000328269983952,
            0.000569299749183,
            0.000571715218332
        };

        // actual h(n)
        auto out = graphManager.out();
        log.Record (areEqual (out, correctOutput, threshold), message);
    }
    {
        const auto message = "VariableLowpass - variable cutoff, static Q";

        const double sampleRate {48000};

        const Buffer impulse {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay input {table, false};

        const double fc_start {8000};
        const double fc_end {9000}; // ramp won't quite make it here

        LookupTable ramp {impulse.size(), InterpolationStrategy::linear};
        GenerateRampTable (ramp, fc_start, fc_end);
        TabPlay cutoff {ramp, false};

        Constant Q {1./sqrt(2.)}; // a Butterworth Q for flatest passband

        VariableLowpass LPF {input, cutoff, Q};
        GraphManager graphManager {LPF};

        graphManager.PrepareToPlay (sampleRate, impulse.size());

        // correct h(n)
        const Buffer correctOutput
        {
            0.155051025721682,
            0.406124190039343,
            0.366898390753871,
            0.125835358920611,
            -0.011352225118524,
            -0.036207299060188,
            -0.018452886571536,
            -0.002238325038983,
            0.002965069043897,
            0.002167298657851,
            0.000523624999030,
            -0.000202424998600,
            -0.000225187531614,
            -0.000073936505870,
            0.000011134676539,
            0.000021860445781,
            0.000008599277382,
            -0.000000448981583,
            -0.000002062050525,
            -0.000000895189294
        };

        // actual h(n)
        auto out = graphManager.out();
        log.Record (areEqual (out, correctOutput, threshold), message);
    }
    {
        const auto message = "VariableLowpass - static cutoff, variable Q";

        const double sampleRate {48000};

        const Buffer impulse {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay input {table, false};

        Constant cutoff {7532};

        const double Qstart {1};
        const double Qend {5}; // ramp won't quite make it here

        LookupTable ramp {impulse.size(), InterpolationStrategy::linear};
        GenerateRampTable (ramp, Qstart, Qend);
        TabPlay Q {ramp, false};

        VariableLowpass LPF {input, cutoff, Q};
        GraphManager graphManager {LPF};

        graphManager.PrepareToPlay (sampleRate, impulse.size());

        // correct h(n)
        const Buffer correctOutput
        {
            0.158063076319065,
            0.445654229851388,
            0.441796434439171,
            0.124517217689172,
            -0.148188977189039,
            -0.205627524183015,
            -0.087758320610617,
            0.058947758910800,
            0.116038102569762,
            0.066613442160732,
            -0.022278731476228,
            -0.071604319461428,
            -0.052303236058048,
            0.004753182262655,
            0.046047387988878,
            0.041761635562071,
            0.004250325632814,
            -0.029930746405034,
            -0.033579680062685,
            -0.008938582045320
        };

        // actual h(n)
        auto out = graphManager.out();
        log.Record (areEqual (out, correctOutput, threshold), message);
    }
    {
        const auto message = "VariableLowpass - variable cutoff, variable Q";

        const double sampleRate {48000};

        const Buffer impulse {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay input {table, false};

        const double fc_start {2000};
        const double fc_end {22000}; // ramp won't quite make it here

        const double Qstart {1};
        const double Qend {5}; // ramp won't quite make it here

        LookupTable fc_ramp {impulse.size(), InterpolationStrategy::linear};
        GenerateRampTable (fc_ramp, fc_start, fc_end);
        TabPlay cutoff {fc_ramp, false};

        LookupTable Qramp {impulse.size(), InterpolationStrategy::linear};
        GenerateRampTable (Qramp, Qstart, Qend);
        TabPlay Q {Qramp, false};

        VariableLowpass LPF {input, cutoff, Q};
        GraphManager graphManager {LPF};

        graphManager.PrepareToPlay (sampleRate, impulse.size());

        // correct h(n)
        const Buffer correctOutput
        {
            0.015084950600541,
            0.066997832083353,
            0.127861184039761,
            0.148498197217211,
            0.110112013320056,
            0.026236428462648,
            -0.049624173976018,
            -0.059020380480883,
            -0.004697325742666,
            0.035946425815398,
            0.010565524445421,
            -0.022466962663657,
            -0.001832380246593,
            0.014438331304450,
            -0.007566662906494,
            -0.002598517141833,
            0.006671399590721,
            -0.005535886218621,
            0.002858298160747,
            -0.000820656537747
        };

        // actual h(n)
        auto out = graphManager.out();
        log.Record (areEqual (out, correctOutput, threshold), message);
    }
    {
        const auto message = "VariableLowpass - partial buffer";

        const double sampleRate {48000};

        const Buffer impulse {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay input {table, false};

        const int partialBufferSize = 10;

        Constant cutoff {4000};
        Constant Q {1./sqrt(2.)}; // a Butterworth Q for flatest passband

        VariableLowpass LPF {input, cutoff, Q};
        GraphManager graphManager {LPF};

        const int bufferSize = impulse.size();
        graphManager.PrepareToPlay (sampleRate, bufferSize);

        // correct h(n)
        const Buffer correctOutput
        {
            0.049489956268677,
            0.162308865290477,
            0.233549623588625,
            0.221340215009241,
            0.171692625848531,
            0.113993079850999,
            0.063870173702844,
            0.027288133761667,
            0.004414880807843,
            -0.007383176569298
        };

        // actual h(n)
        auto out = graphManager.out (1, partialBufferSize);
        log.Record (areEqual (out, correctOutput, partialBufferSize, threshold), message);
    }
    {
        const double sampleRate {48000};

        const Buffer impulse {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay input {table, false};

        const auto message = "VariableLowpass - full buffer, partial buffer";

        const int bufferSize = 10;
        const int partialBufferSize = 5;

        Constant cutoff {4000};
        Constant Q {1./sqrt(2.)}; // a Butterworth Q for flatest passband

        VariableLowpass LPF {input, cutoff, Q};
        GraphManager graphManager {LPF};

        graphManager.PrepareToPlay (sampleRate, bufferSize);

        // correct h(n)
        const Buffer correctOutput1
        {
            0.049489956268677,
            0.162308865290477,
            0.233549623588625,
            0.221340215009241,
            0.171692625848531,
            0.113993079850999,
            0.063870173702844,
            0.027288133761667,
            0.004414880807843,
            -0.007383176569298
        };
        const Buffer correctOutput2
        {
            -0.011556264996378,
            -0.011261623490818,
            -0.008891555974914,
            -0.005999459231733,
            -0.003430564340674
        };

        // actual h(n)
        auto out = graphManager.out();
        auto const & out2 = graphManager.out (1, partialBufferSize);

        log.Record (areEqual (out, correctOutput1, threshold) &&
                    areEqual (out2, correctOutput2, partialBufferSize, threshold),
                    message);
    }
    {
        const double sampleRate {48000};

        const Buffer impulse {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay input {table, false};

        const auto message = "VariableLowpass - partial buffer, full buffer";

        const int bufferSize = 10;
        const int partialBufferSize = 5;

        Constant cutoff {4000};
        Constant Q {1./sqrt(2.)}; // a Butterworth Q for flatest passband

        VariableLowpass LPF {input, cutoff, Q};
        GraphManager graphManager {LPF};

        graphManager.PrepareToPlay (sampleRate, bufferSize);

        // correct h(n)
        const Buffer correctOutput1
        {
            0.049489956268677,
            0.162308865290477,
            0.233549623588625,
            0.221340215009241,
            0.171692625848531
        };
        const Buffer correctOutput2
        {
            0.113993079850999,
            0.063870173702844,
            0.027288133761667,
            0.004414880807843,
            -0.007383176569298,
            -0.011556264996378,
            -0.011261623490818,
            -0.008891555974914,
            -0.005999459231733,
            -0.003430564340674
        };

        // actual h(n)
        auto out = graphManager.out(1, partialBufferSize);
        auto const & out2 = graphManager.out();

        log.Record (areEqual (out, correctOutput1, partialBufferSize, threshold) &&
                    areEqual (out2, correctOutput2, threshold),
                    message);
    }
    {
        const double sampleRate {48000};

        const Buffer impulse {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay input {table, false};

        const auto message = "VariableLowpass - full buffer, PrepareToPlay, full buffer";

        Constant cutoff {4000};
        Constant Q {1./sqrt(2.)}; // a Butterworth Q for flatest passband

        VariableLowpass LPF {input, cutoff, Q};
        GraphManager graphManager {LPF};

        graphManager.PrepareToPlay (sampleRate, impulse.size());

        // correct h(n)
        const Buffer correctOutput
        {
            0.049489956268677,
            0.162308865290477,
            0.233549623588625,
            0.221340215009241,
            0.171692625848531,
            0.113993079850999,
            0.063870173702844,
            0.027288133761667,
            0.004414880807843,
            -0.007383176569298,
            -0.011556264996378,
            -0.011261623490818,
            -0.008891555974914,
            -0.005999459231733,
            -0.003430564340674,
            -0.001524566132665,
            -0.000312473314931,
            0.000328269983952,
            0.000569299749183,
            0.000571715218332
        };

        auto out = graphManager.out();

        // reset filter memory
        graphManager.PrepareToPlay (sampleRate, impulse.size());

        auto const & out2 = graphManager.out();

        log.Record (areEqual (out, correctOutput, threshold) &&
                    areEqual (out2, correctOutput, threshold),
                    message);
    }
}

#endif
