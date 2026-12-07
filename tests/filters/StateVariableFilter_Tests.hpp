// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef StateVariableFilter_Tests_hpp
#define StateVariableFilter_Tests_hpp

#include "../helper_functions.hpp"
#include <LST/GraphManager.hpp>
#include <LST/filters/StateVariableFilter.hpp>
#include <LST/math/Constant.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/TabPlay.hpp>
#include <cmath>

void TestStateVariableFilter (TestLog & log, const double threshold)
{
    const double butterworth_Q {1. / std::sqrt (2.)};
    {
        const auto message = "StateVariableFilter - LP, static cutoff, static Q";

        const double sampleRate {48000};

        const Buffer impulse {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay input {table, false};

        Constant cutoff {4000};
        Constant Q {butterworth_Q}; // a Butterworth Q for flatest passband

        StateVariableFilter SVF {StateVariableFilter::Type::LOWPASS, input, cutoff, Q};
        GraphManager graphManager {SVF};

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
        const auto message = "StateVariableFilter - LP, variable cutoff, static Q";

        const double sampleRate {48000};

        const Buffer impulse {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay input {table, false};

        const double fc_start {8000};
        const double fc_end {9000}; // ramp won't quite make it here

        LookupTable ramp {impulse.size(), InterpolationStrategy::linear};
        GenerateRampTable (ramp, fc_start, fc_end);
        TabPlay cutoff {ramp, false};

        Constant Q {butterworth_Q}; // a Butterworth Q for flatest passband

        StateVariableFilter SVF {StateVariableFilter::Type::LOWPASS, input, cutoff, Q};
        GraphManager graphManager {SVF};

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
        const auto message = "StateVariableFilter - LP, static cutoff, variable Q";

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

        StateVariableFilter SVF {StateVariableFilter::Type::LOWPASS, input, cutoff, Q};
        GraphManager graphManager {SVF};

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
        const auto message = "StateVariableFilter - LP, variable cutoff, variable Q";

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

        StateVariableFilter SVF {StateVariableFilter::Type::LOWPASS, input, cutoff, Q};
        GraphManager graphManager {SVF};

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
        const auto message = "StateVariableFilter - HP, static cutoff, static Q";

        const double sampleRate {48000};

        const Buffer impulse {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay input {table, false};

        Constant cutoff {5432};
        Constant Q {butterworth_Q}; // a Butterworth Q for flatest passband

        StateVariableFilter SVF {StateVariableFilter::Type::HIGHPASS, input, cutoff, Q};
        GraphManager graphManager {SVF};

        graphManager.PrepareToPlay (sampleRate, impulse.size());

        // correct h(n)
        const Buffer correctOutput
        {
            0.601336348057023,
            -0.579166811070131,
            -0.220762053982281,
            -0.015490526160340,
            0.065284403888174,
            0.073399173964030,
            0.052049305235881,
            0.026922211929270,
            0.008735717978820,
            -0.000862471531835,
            -0.004113190671143,
            -0.003947030126128,
            -0.002576924336524,
            -0.001217533248821,
            -0.000312879551402,
            0.000124220034434,
            0.000244088986593,
            0.000207315459469,
            0.000125017093602,
            0.000053234870202
        };

        // actual h(n)
        auto out = graphManager.out();
        log.Record (areEqual (out, correctOutput, threshold), message);
    }
    {
        const auto message = "StateVariableFilter - HP, variable cutoff, static Q";

        const double sampleRate {48000};

        const Buffer impulse {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay input {table, false};

        const double fc_start {10000};
        const double fc_end {11000}; // ramp won't quite make it here

        LookupTable ramp {impulse.size(), InterpolationStrategy::linear};
        GenerateRampTable (ramp, fc_start, fc_end);
        TabPlay cutoff {ramp, false};

        Constant Q {butterworth_Q}; // a Butterworth Q for flatest passband

        StateVariableFilter SVF {StateVariableFilter::Type::HIGHPASS, input, cutoff, Q};
        GraphManager graphManager {SVF};

        graphManager.PrepareToPlay (sampleRate, impulse.size());

        // correct h(n)
        const Buffer correctOutput
        {
            0.373977880169064,
            -0.630421255179870,
            0.111801255275896,
            0.150533480892575,
            0.022346223894655,
            -0.021620613391530,
            -0.009976490543123,
            0.001339887492720,
            0.002165661096636,
            0.000293001038571,
            -0.000322353766067,
            -0.000127897777369,
            0.000029278716467,
            0.000029304628289,
            0.000000903157936,
            -0.000005040701813,
            -0.000001138923080,
            0.000000680527024,
            0.000000322799747,
            -0.000000064624377
        };

        // actual h(n)
        auto out = graphManager.out();
        log.Record (areEqual (out, correctOutput, threshold), message);
    }
    {
        const auto message = "StateVariableFilter - HP, static cutoff, variable Q";

        const double sampleRate {48000};

        const Buffer impulse {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay input {table, false};

        Constant cutoff {1234};

        const double Qstart {2};
        const double Qend {10}; // ramp won't quite make it here

        LookupTable ramp {impulse.size(), InterpolationStrategy::linear};
        GenerateRampTable (ramp, Qstart, Qend);
        TabPlay Q {ramp, false};

        StateVariableFilter SVF {StateVariableFilter::Type::HIGHPASS, input, cutoff, Q};
        GraphManager graphManager {SVF};

        graphManager.PrepareToPlay (sampleRate, impulse.size());

        // correct h(n)
        const Buffer correctOutput
        {
            0.955089709391627,
            -0.085987413135562,
            -0.094694091623489,
            -0.103963812118678,
            -0.112548481791575,
            -0.119661450020221,
            -0.124783037224463,
            -0.127571341192058,
            -0.127817890951512,
            -0.125423628833803,
            -0.120384339328194,
            -0.112780352452109,
            -0.102767942273370,
            -0.090571106106193,
            -0.076473068594554,
            -0.060807219505014,
            -0.043947407515348,
            -0.026297643330010,
            -0.008281348520712,
            0.009669660516532
        };

        // actual h(n)
        auto out = graphManager.out();
        log.Record (areEqual (out, correctOutput, threshold), message);
    }
    {
        const auto message = "StateVariableFilter - HP, variable cutoff, variable Q";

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

        StateVariableFilter SVF {StateVariableFilter::Type::HIGHPASS, input, cutoff, Q};
        GraphManager graphManager {SVF};

        graphManager.PrepareToPlay (sampleRate, impulse.size());

        // correct h(n)
        const Buffer correctOutput
        {
            0.870333473835148,
            -0.221286591531458,
            -0.191933621632611,
            -0.142241080448251,
            -0.063185367021388,
            0.023330906319686,
            0.070859741660388,
            0.048059871519541,
            -0.013721493110630,
            -0.037533568874195,
            -0.000806129356527,
            0.023495848398267,
            -0.003671810664872,
            -0.012931556420365,
            0.009676547151934,
            0.000273956925387,
            -0.005726100084179,
            0.005738188248562,
            -0.003500002671572,
            0.001429633975664
        };

        // actual h(n)
        auto out = graphManager.out();
        log.Record (areEqual (out, correctOutput, threshold), message);
    }
    {
        const auto message = "StateVariableFilter - BP, static cutoff, static Q";

        const double sampleRate {48000};

        const Buffer impulse {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay input {table, false};

        Constant cutoff {6000};
        Constant Q {butterworth_Q}; // a Butterworth Q for flatest passband

        StateVariableFilter SVF {StateVariableFilter::Type::BANDPASS, input, cutoff, Q};
        GraphManager graphManager {SVF};

        graphManager.PrepareToPlay (sampleRate, impulse.size());

        // correct h(n)
        const Buffer correctOutput
        {
            0.235702260395516,
            0.222222222222222,
            -0.104756560175785,
            -0.172839506172839,
            -0.128035795770404,
            -0.063100137174211,
            -0.016812781262780,
            0.005182136869380,
            0.010490025916094,
            0.008162712323663,
            0.004199203677219,
            0.001238143086439,
            -0.000232402062406,
            -0.000631825127865,
            -0.000518223089115,
            -0.000277977038019,
            -0.000089338235091,
            0.000008430116870,
            0.000037727402104,
            0.000032759696862

        };

        // actual h(n)
        auto out = graphManager.out();
        log.Record (areEqual (out, correctOutput, threshold), message);
    }
    {
        const auto message = "StateVariableFilter - BP, variable cutoff, static Q";

        const double sampleRate {48000};

        const Buffer impulse {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay input {table, false};

        const double fc_start {12000};
        const double fc_end {13000}; // ramp won't quite make it here

        LookupTable ramp {impulse.size(), InterpolationStrategy::linear};
        GenerateRampTable (ramp, fc_start, fc_end);
        TabPlay cutoff {ramp, false};

        Constant Q {butterworth_Q}; // a Butterworth Q for flatest passband

        StateVariableFilter SVF {StateVariableFilter::Type::BANDPASS, input, cutoff, Q};
        GraphManager graphManager {SVF};

        graphManager.PrepareToPlay (sampleRate, impulse.size());

        // correct h(n)
        const Buffer correctOutput
        {
            0.292893218813452,
            -0.001119268949839,
            -0.340884497727029,
            0.004480132475431,
            0.058019631238853,
            -0.002380753393280,
            -0.009812183517902,
            0.000829699916970,
            0.001633426840572,
            -0.000237235032532,
            -0.000263698083533,
            0.000060054518507,
            0.000040308825303,
            -0.000013892809995,
            -0.000005583356964,
            0.000002972889765,
            0.000000629481822,
            -0.000000588496425,
            -0.000000033992606,
            0.000000106557476
        };

        // actual h(n)
        auto out = graphManager.out();
        log.Record (areEqual (out, correctOutput, threshold), message);
    }
    {
        const auto message = "StateVariableFilter - BP, static cutoff, variable Q";

        const double sampleRate {48000};

        const Buffer impulse {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay input {table, false};

        Constant cutoff {2345};

        const double Qstart {3};
        const double Qend {7}; // ramp won't quite make it here

        LookupTable ramp {impulse.size(), InterpolationStrategy::linear};
        GenerateRampTable (ramp, Qstart, Qend);
        TabPlay Q {ramp, false};

        StateVariableFilter SVF {StateVariableFilter::Type::BANDPASS, input, cutoff, Q};
        GraphManager graphManager {SVF};

        graphManager.PrepareToPlay (sampleRate, impulse.size());

        // correct h(n)
        const Buffer correctOutput
        {
            0.143837273456301,
            0.261864315973761,
            0.202571837705773,
            0.131198903571958,
            0.054399192418356,
            -0.021180129440656,
            -0.089400687136371,
            -0.145081827225190,
            -0.184360545750145,
            -0.204935227923989,
            -0.206176390974903,
            -0.189099074915449,
            -0.156203117585204,
            -0.111198333559232,
            -0.058640720432165,
            -0.003512520909183,
            0.049217232961655,
            0.095014431802244,
            0.130149107807177,
            0.151982790511884
        };

        // actual h(n)
        auto out = graphManager.out();
        log.Record (areEqual (out, correctOutput, threshold), message);
    }
    {
        const auto message = "StateVariableFilter - BP, variable cutoff, variable Q";

        const double sampleRate {48000};

        const Buffer impulse {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay input {table, false};

        const double fc_start {22000};
        const double fc_end {2000}; // ramp won't quite make it here

        const double Qstart {5};
        const double Qend {1}; // ramp won't quite make it here

        LookupTable fc_ramp {impulse.size(), InterpolationStrategy::linear};
        GenerateRampTable (fc_ramp, fc_start, fc_end);
        TabPlay cutoff {fc_ramp, false};

        LookupTable Qramp {impulse.size(), InterpolationStrategy::linear};
        GenerateRampTable (Qramp, Qstart, Qend);
        TabPlay Q {Qramp, false};

        StateVariableFilter SVF {StateVariableFilter::Type::BANDPASS, input, cutoff, Q};
        GraphManager graphManager {SVF};

        graphManager.PrepareToPlay (sampleRate, impulse.size());

        // correct h(n)
        const Buffer correctOutput
        {
            0.126144658544338,
            -0.343382997290251,
            0.304609884028645,
            -0.060294494183012,
            -0.350032785764615,
            0.644454949839030,
            -0.435692152686452,
            -0.242577346022721,
            0.622370798669466,
            -0.094562253190886,
            -0.516146449237913,
            0.087582175937349,
            0.418432113725966,
            0.113850437948524,
            -0.222966359293364,
            -0.257263854016884,
            -0.106037892549312,
            0.042101228093303,
            0.115702392599363,
            0.129451068483127
        };

        // actual h(n)
        auto out = graphManager.out();
        log.Record (areEqual (out, correctOutput, threshold), message);
    }
    {
        const auto message = "StateVariableFilter - peaking, static cutoff, static Q";

        const double sampleRate {48000};

        const Buffer impulse {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay input {table, false};

        Constant cutoff {12345};
        Constant Q {butterworth_Q}; // a Butterworth Q

        StateVariableFilter SVF {StateVariableFilter::Type::PEAK, input, cutoff, Q};
        GraphManager graphManager {SVF};

        graphManager.PrepareToPlay (sampleRate, impulse.size());

        // correct h(n)
        const Buffer correctOutput
        {
            0.026456528343934,
            1.170667960682125,
            -0.040039409943987,
            -0.199315719060059,
            0.017435899384640,
            0.033373241806131,
            -0.004766038068220,
            -0.005490276538427,
            0.001110589267945,
            0.000885935442482,
            -0.000237974267039,
            -0.000139849066673,
            0.000048347563616,
            0.000021505311757,
            -0.000009456973417,
            -0.000003199975526,
            0.000001796561631,
            0.000000455551362,
            -0.000000333235124,
            -0.000000060753257

        };

        // actual h(n)
        auto out = graphManager.out();
        log.Record (areEqual (out, correctOutput, threshold), message);
    }
    {
        const auto message = "StateVariableFilter - peaking, variable cutoff, static Q";

        const double sampleRate {48000};

        const Buffer impulse {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay input {table, false};

        const double fc_start {15000};
        const double fc_end {8000}; // ramp won't quite make it here

        LookupTable ramp {impulse.size(), InterpolationStrategy::linear};
        GenerateRampTable (ramp, fc_start, fc_end);
        TabPlay cutoff {ramp, false};

        Constant Q {butterworth_Q}; // a Butterworth Q

        StateVariableFilter SVF {StateVariableFilter::Type::PEAK, input, cutoff, Q};
        GraphManager graphManager {SVF};

        graphManager.PrepareToPlay (sampleRate, impulse.size());

        // correct h(n)
        const Buffer correctOutput
        {
            0.231469012645520,
            1.137837009852594,
            -0.307839289122779,
            -0.125591562845223,
            0.104778670670369,
            -0.003619599981834,
            -0.019400590263814,
            0.003809158590298,
            0.003163781283330,
            -0.000851046600623,
            -0.000571741894230,
            0.000118718263670,
            0.000116224099556,
            -0.000001959963327,
            -0.000021824850405,
            -0.000005690106463,
            0.000002313882575,
            0.000002024993874,
            0.000000418683873,
            -0.000000224778209
        };

        // actual h(n)
        auto out = graphManager.out();
        log.Record (areEqual (out, correctOutput, threshold), message);
    }
    {
        const auto message = "StateVariableFilter - peaking, static cutoff, variable Q";

        const double sampleRate {48000};

        const Buffer impulse {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay input {table, false};

        Constant cutoff {5678};

        const double Qstart {8};
        const double Qend {2}; // ramp won't quite make it here

        LookupTable ramp {impulse.size(), InterpolationStrategy::linear};
        GenerateRampTable (ramp, Qstart, Qend);
        TabPlay Q {ramp, false};

        StateVariableFilter SVF {StateVariableFilter::Type::PEAK, input, cutoff, Q};
        GraphManager graphManager {SVF};

        graphManager.PrepareToPlay (sampleRate, impulse.size());

        // correct h(n)
        const Buffer correctOutput
        {
            -0.706398755345087,
            0.922423633235698,
            1.241763714815145,
            0.903603956340513,
            0.138734536592830,
            -0.623742030748391,
            -0.995935923680534,
            -0.827807673421946,
            -0.261621398975047,
            0.371324263683770,
            0.742316853190224,
            0.695391235239711,
            0.308239165549200,
            -0.176763630336539,
            -0.500191237417018,
            -0.523690203301692,
            -0.285360090128053,
            0.047212737346223,
            0.287140609704839,
            0.332103027489404
        };

        // actual h(n)
        auto out = graphManager.out();
        log.Record (areEqual (out, correctOutput, threshold), message);
    }
    {
        const auto message = "StateVariableFilter - peaking, variable cutoff, variable Q";

        const double sampleRate {48000};

        const Buffer impulse {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay input {table, false};

        const double fc_start {1000};
        const double fc_end {23000}; // ramp won't quite make it here

        const double Qstart {4};
        const double Qend {1}; // ramp won't quite make it here

        LookupTable fc_ramp {impulse.size(), InterpolationStrategy::linear};
        GenerateRampTable (fc_ramp, fc_start, fc_end);
        TabPlay cutoff {fc_ramp, false};

        LookupTable Qramp {impulse.size(), InterpolationStrategy::linear};
        GenerateRampTable (Qramp, Qstart, Qend);
        TabPlay Q {Qramp, false};

        StateVariableFilter SVF {StateVariableFilter::Type::PEAK, input, cutoff, Q};
        GraphManager graphManager {SVF};

        graphManager.PrepareToPlay (sampleRate, impulse.size());

        // correct h(n)
        const Buffer correctOutput
        {
            -0.975528361077054,
            0.081535707629246,
            0.149122568884426,
            0.202130165524115,
            0.193738314918138,
            0.096555873812890,
            -0.046110868390217,
            -0.119699413086451,
            -0.053662931659949,
            0.053826363090397,
            0.046614964062355,
            -0.030169334420515,
            -0.019519670373368,
            0.022878503246915,
            -0.003597175361360,
            -0.007595694476643,
            0.007847645999888,
            -0.004391382045791,
            0.001610074946361,
            -0.000292621088559
        };

        // actual h(n)
        auto out = graphManager.out();
        log.Record (areEqual (out, correctOutput, threshold), message);
    }
    {
        const auto message = "StateVariableFilter - notch, static cutoff, static Q";

        const double sampleRate {48000};

        const Buffer impulse {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay input {table, false};

        Constant cutoff {19000};
        Constant Q {butterworth_Q}; // a Butterworth Q

        StateVariableFilter SVF {StateVariableFilter::Type::NOTCH, input, cutoff, Q};
        GraphManager graphManager {SVF};

        graphManager.PrepareToPlay (sampleRate, impulse.size());

        // correct h(n)
        const Buffer correctOutput
        {
            0.699076146960720,
            0.333793402176846,
            0.050484122941928,
            -0.188899051509828,
            0.189431897477072,
            -0.134912724243688,
            0.074226333699301,
            -0.028618175872954,
            0.002190719638743,
            0.008964383071815,
            -0.010815791860823,
            0.008427998063359,
            -0.005042245776047,
            0.002237377432158,
            -0.000474181745455,
            -0.000364840911988,
            0.000593488593992,
            -0.000513052390521,
            0.000332793638574,
            -0.000164871299719
        };

        // actual h(n)
        auto out = graphManager.out();
        log.Record (areEqual (out, correctOutput, threshold), message);
    }
    {
        const auto message = "StateVariableFilter - notch, variable cutoff, static Q";

        const double sampleRate {48000};

        const Buffer impulse {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay input {table, false};

        const double fc_start {5000};
        const double fc_end {6000}; // ramp won't quite make it here

        LookupTable ramp {impulse.size(), InterpolationStrategy::linear};
        GenerateRampTable (ramp, fc_start, fc_end);
        TabPlay cutoff {ramp, false};

        Constant Q {butterworth_Q}; // a Butterworth Q

        StateVariableFilter SVF {StateVariableFilter::Type::NOTCH, input, cutoff, Q};
        GraphManager graphManager {SVF};

        graphManager.PrepareToPlay (sampleRate, impulse.size());

        // correct h(n)
        const Buffer correctOutput
        {
            0.699076146960720,
            -0.331732457406345,
            0.054739484338739,
            0.191028222519618,
            0.186362312744372,
            0.127046573779861,
            0.064418709648376,
            0.020049490383917,
            -0.003183075356546,
            -0.010828146223168,
            -0.010051208420991,
            -0.006362975476944,
            -0.002833575211547,
            -0.000571809658116,
            0.000439430434903,
            0.000640111086472,
            0.000477489024935,
            0.000244483433178,
            0.000072481425772,
            -0.000013888760310
        };

        // actual h(n)
        auto out = graphManager.out();
        log.Record (areEqual (out, correctOutput, threshold), message);
    }
    {
        const auto message = "StateVariableFilter - notch, static cutoff, variable Q";

        const double sampleRate {48000};

        const Buffer impulse {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay input {table, false};

        Constant cutoff {9753};

        const double Qstart {7};
        const double Qend {3}; // ramp won't quite make it here

        LookupTable ramp {impulse.size(), InterpolationStrategy::linear};
        GenerateRampTable (ramp, Qstart, Qend);
        TabPlay Q {ramp, false};

        StateVariableFilter SVF {StateVariableFilter::Type::NOTCH, input, cutoff, Q};
        GraphManager graphManager {SVF};

        graphManager.PrepareToPlay (sampleRate, impulse.size());

        // correct h(n)
        const Buffer correctOutput
        {
            0.936013185480329,
            -0.035680958866756,
            0.106679526962173,
            0.092141398553540,
            -0.046584289925947,
            -0.110067804121727,
            -0.018536964631388,
            0.089725295383790,
            0.066339768774778,
            -0.044345091600374,
            -0.083999244234451,
            -0.006469060022962,
            0.071240359961099,
            0.044678529261452,
            -0.038394868916197,
            -0.059998776595770,
            0.000872273341102,
            0.052275231647145,
            0.027386465659272,
            -0.029682145923386
        };

        // actual h(n)
        auto out = graphManager.out();
        log.Record (areEqual (out, correctOutput, threshold), message);
    }
    {
        const auto message = "StateVariableFilter - notch, variable cutoff, variable Q";

        const double sampleRate {48000};

        const Buffer impulse {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay input {table, false};

        const double fc_start {5000};
        const double fc_end {8000}; // ramp won't quite make it here

        const double Qstart {2};
        const double Qend {6}; // ramp won't quite make it here

        LookupTable fc_ramp {impulse.size(), InterpolationStrategy::linear};
        GenerateRampTable (fc_ramp, fc_start, fc_end);
        TabPlay cutoff {fc_ramp, false};

        LookupTable Qramp {impulse.size(), InterpolationStrategy::linear};
        GenerateRampTable (Qramp, Qstart, Qend);
        TabPlay Q {Qramp, false};

        StateVariableFilter SVF {StateVariableFilter::Type::NOTCH, input, cutoff, Q};
        GraphManager graphManager {SVF};

        graphManager.PrepareToPlay (sampleRate, impulse.size());

        // correct h(n)
        const Buffer correctOutput
        {
            0.867912141171591,
            -0.165034627169521,
            -0.013323910160279,
            0.091227183308604,
            0.124590170092077,
            0.093706256849255,
            0.028957984651005,
            -0.031493715880148,
            -0.059325135592794,
            -0.047793519717409,
            -0.012016994559034,
            0.022163599386581,
            0.034357503280361,
            0.021236472743718,
            -0.003481397167517,
            -0.020312381030265,
            -0.018420172799549,
            -0.002622768824864,
            0.012083276479670,
            0.013724931606182
        };

        // actual h(n)
        auto out = graphManager.out();
        log.Record (areEqual (out, correctOutput, threshold), message);
    }
    {
        const auto message = "StateVariableFilter - alpass, static cutoff, static Q";

        const double sampleRate {48000};

        const Buffer impulse {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay input {table, false};

        Constant cutoff {1000};
        Constant Q {butterworth_Q}; // a Butterworth Q

        StateVariableFilter SVF {StateVariableFilter::Type::ALLPASS, input, cutoff, Q};
        GraphManager graphManager {SVF};

        graphManager.PrepareToPlay (sampleRate, impulse.size());

        // correct h(n)
        const Buffer correctOutput
        {
            0.831005589346758,
            -0.306782496406278,
            -0.247485158706534,
            -0.194332006732263,
            -0.147117325339999,
            -0.105577140883831,
            -0.069403201593623,
            -0.038255288942416,
            -0.011771949205042,
            0.010420255917799,
            0.028698874246772,
            0.043438954537423,
            0.055007593854492,
            0.063759530968809,
            0.070033678032054,
            0.074150486295284,
            0.076410046187203,
            0.077090827410822,
            0.076448970634743,
            0.074718048657965
        };

        // actual h(n)
        auto out = graphManager.out();
        log.Record (areEqual (out, correctOutput, threshold), message);
    }
    {
        const auto message = "StateVariableFilter - alpass, variable cutoff, static Q";

        const double sampleRate {48000};

        const Buffer impulse {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay input {table, false};

        const double fc_start {6500};
        const double fc_end {7500}; // ramp won't quite make it here

        LookupTable ramp {impulse.size(), InterpolationStrategy::linear};
        GenerateRampTable (ramp, fc_start, fc_end);
        TabPlay cutoff {ramp, false};

        Constant Q {butterworth_Q}; // a Butterworth Q

        StateVariableFilter SVF {StateVariableFilter::Type::ALLPASS, input, cutoff, Q};
        GraphManager graphManager {SVF};

        graphManager.PrepareToPlay (sampleRate, impulse.size());

        // correct h(n)
        const Buffer correctOutput
        {
            0.305797522864985,
            -0.593391591322140,
            0.397796202248347,
            0.516679757636056,
            0.314069719199693,
            0.107142016137571,
            -0.004555827299890,
            -0.035071264872459,
            -0.026963241974059,
            -0.011433712762184,
            -0.001340407359916,
            0.002187847389034,
            0.002070010579848,
            0.000976701071172,
            0.000168786417791,
            -0.000140904145385,
            -0.000150391233780,
            -0.000072405198027,
            -0.000012360437717,
            0.000010324196389
        };

        // actual h(n)
        auto out = graphManager.out();
        log.Record (areEqual (out, correctOutput, threshold), message);
    }
    {
        const auto message = "StateVariableFilter - alpass, static cutoff, variable Q";

        const double sampleRate {48000};

        const Buffer impulse {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay input {table, false};

        Constant cutoff {6420};

        const double Qstart {1};
        const double Qend {3}; // ramp won't quite make it here

        LookupTable ramp {impulse.size(), InterpolationStrategy::linear};
        GenerateRampTable (ramp, Qstart, Qend);
        TabPlay Q {ramp, false};

        StateVariableFilter SVF {StateVariableFilter::Type::ALLPASS, input, cutoff, Q};
        GraphManager graphManager {SVF};

        graphManager.PrepareToPlay (sampleRate, impulse.size());

        // correct h(n)
        const Buffer correctOutput
        {
            0.457251142496502,
            -0.491851560735055,
            0.231204588154795,
            0.435327261648929,
            0.318101104875552,
            0.101716797737462,
            -0.062498333381507,
            -0.119725169979771,
            -0.089699367206026,
            -0.024864664966703,
            0.027402655886995,
            0.044940259867885,
            0.031616148424054,
            0.005678622493495,
            -0.014554746000290,
            -0.020037650301037,
            -0.012559805436358,
            -0.000306987690919,
            0.008470313433175,
            0.009889087245314
        };

        // actual h(n)
        auto out = graphManager.out();
        log.Record (areEqual (out, correctOutput, threshold), message);
    }
    {
        const auto message = "StateVariableFilter - alpass, variable cutoff, variable Q";

        const double sampleRate {48000};

        const Buffer impulse {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay input {table, false};

        const double fc_start {12000};
        const double fc_end {6000}; // ramp won't quite make it here

        const double Qstart {3};
        const double Qend {4}; // ramp won't quite make it here

        LookupTable fc_ramp {impulse.size(), InterpolationStrategy::linear};
        GenerateRampTable (fc_ramp, fc_start, fc_end);
        TabPlay cutoff {fc_ramp, false};

        LookupTable Qramp {impulse.size(), InterpolationStrategy::linear};
        GenerateRampTable (Qramp, Qstart, Qend);
        TabPlay Q {Qramp, false};

        StateVariableFilter SVF {StateVariableFilter::Type::ALLPASS, input, cutoff, Q};
        GraphManager graphManager {SVF};

        graphManager.PrepareToPlay (sampleRate, impulse.size());

        // correct h(n)
        const Buffer correctOutput
        {
            0.714285714285714,
            -0.009666429003727,
            0.493366203807951,
            0.071195331526777,
            -0.344043597948957,
            -0.143418998925383,
            0.204116717523345,
            0.187461258217507,
            -0.063162293003780,
            -0.173215778964519,
            -0.056989036326490,
            0.092212121840282,
            0.110640592692409,
            0.018002283218741,
            -0.069185425139125,
            -0.077683565901442,
            -0.022838721865881,
            0.036691542278257,
            0.058361197105207,
            0.038763243081044
        };

        // actual h(n)
        auto out = graphManager.out();
        log.Record (areEqual (out, correctOutput, threshold), message);
    }
    {
        const auto message = "StateVariableFilter - partial buffer";

        const double sampleRate {48000};

        const Buffer impulse {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay input {table, false};

        const int partialBufferSize = 10;

        Constant cutoff {4000};
        Constant Q {butterworth_Q}; // a Butterworth Q for flatest passband

        StateVariableFilter SVF {StateVariableFilter::Type::LOWPASS, input, cutoff, Q};
        GraphManager graphManager {SVF};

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

        const auto message = "StateVariableFilter - full buffer, partial buffer";

        const int bufferSize = 10;
        const int partialBufferSize = 5;

        Constant cutoff {4000};
        Constant Q {butterworth_Q}; // a Butterworth Q for flatest passband

        StateVariableFilter SVF {StateVariableFilter::Type::LOWPASS, input, cutoff, Q};
        GraphManager graphManager {SVF};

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

        const auto message = "StateVariableFilter - partial buffer, full buffer";

        const int bufferSize = 10;
        const int partialBufferSize = 5;

        Constant cutoff {4000};
        Constant Q {butterworth_Q}; // a Butterworth Q for flatest passband

        StateVariableFilter SVF {StateVariableFilter::Type::LOWPASS, input, cutoff, Q};
        GraphManager graphManager {SVF};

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

        const auto message = "StateVariableFilter - full buffer, PrepareToPlay, full buffer";

        Constant cutoff {4000};
        Constant Q {butterworth_Q}; // a Butterworth Q for flatest passband

        StateVariableFilter SVF {StateVariableFilter::Type::LOWPASS, input, cutoff, Q};
        GraphManager graphManager {SVF};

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
