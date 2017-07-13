
#ifndef FeedbackDelayNetwork_Tests_hpp
#define FeedbackDelayNetwork_Tests_hpp

#include "FeedbackDelayNetwork.hpp"
#include "LookupTableNew.hpp"
#include "TabPlay.h"

void TestFeedbackDelayNetwork()
{
    {
        // single-sample delay
        const double sampleRate = 48000;

        LookupTableNew inputTable{std::vector<double>{4,3,2,1}};
        const size_t framesPerBuffer = inputTable.size();
        TabPlay input{&inputTable,false};

        const std::vector<double> inputGains{1.};
        const std::vector<double> delayTimes{1./sampleRate};
        const std::vector<double> delayMixdownGains{1.};
        const std::vector<std::vector<double>> feedbackMatrix{{0}};
        const double wetDryMix = 1.;
        const double masterGain = 1.;

        const std::vector<double> correctOutput1{0,4,3,2};
        const std::vector<double> correctOutput2{1,0,0,0};

        FeedbackDelayNetwork fdn(&input, inputGains, delayTimes, feedbackMatrix, delayMixdownGains, wetDryMix, masterGain);
        
        GraphManager graphManager(&fdn);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        {
            const auto output = graphManager.out();
            assert(areEqual(output, correctOutput1, THRESHOLD));
        }
        {
            const auto output = graphManager.out();
            assert(areEqual(output, correctOutput2, THRESHOLD));
        }
    }
    {
        // single-sample delay, wet/dry mix = 0.5;
        const double sampleRate = 48000;
        
        LookupTableNew inputTable{std::vector<double>{4,3,2,1}};
        const size_t framesPerBuffer = inputTable.size();
        TabPlay input{&inputTable,false};
        
        const std::vector<double> inputGains{1.};
        const std::vector<double> delayTimes{1./sampleRate};
        const std::vector<double> delayMixdownGains{1.};
        const std::vector<std::vector<double>> feedbackMatrix{{0}};
        const double wetDryMix = 0.5;
        const double masterGain = 1.;
        
        const std::vector<double> correctOutput1{2,3.5,2.5,1.5};
        const std::vector<double> correctOutput2{0.5,0,0,0};
        
        FeedbackDelayNetwork fdn(&input, inputGains, delayTimes, feedbackMatrix, delayMixdownGains, wetDryMix, masterGain);
        
        GraphManager graphManager(&fdn);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        {
            const auto output = graphManager.out();
            assert(areEqual(output, correctOutput1, THRESHOLD));
        }
        {
            const auto output = graphManager.out();
            assert(areEqual(output, correctOutput2, THRESHOLD));
        }
    }
    {
        // single-sample delay, test master gain (= 2)
        const double sampleRate = 48000;
        
        LookupTableNew inputTable{std::vector<double>{4,3,2,1}};
        const size_t framesPerBuffer = inputTable.size();
        TabPlay input{&inputTable,false};
        
        const std::vector<double> inputGains{1.};
        const std::vector<double> delayTimes{1./sampleRate};
        const std::vector<double> delayMixdownGains{1.};
        const std::vector<std::vector<double>> feedbackMatrix{{0}};
        const double wetDryMix = 1.;
        const double masterGain = 2.;
        
        const std::vector<double> correctOutput1{0,8,6,4};
        const std::vector<double> correctOutput2{2,0,0,0};
        
        FeedbackDelayNetwork fdn(&input, inputGains, delayTimes, feedbackMatrix, delayMixdownGains, wetDryMix, masterGain);
        
        GraphManager graphManager(&fdn);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        {
            const auto output = graphManager.out();
            assert(areEqual(output, correctOutput1, THRESHOLD));
        }
        {
            const auto output = graphManager.out();
            assert(areEqual(output, correctOutput2, THRESHOLD));
        }
    }
    {
        // 1-sample delay and 2-sample delay
        const double sampleRate = 48000;
        
        LookupTableNew inputTable{std::vector<double>{4,3,2,1}};
        const size_t framesPerBuffer = inputTable.size();
        TabPlay input{&inputTable,false};
        
        const std::vector<double> inputGains{1., 1.};
        const std::vector<double> delayTimes{1./sampleRate, 2./sampleRate};
        const std::vector<double> delayMixdownGains{1., 1.};
        const std::vector<std::vector<double>> feedbackMatrix
        {
            {0,0},
            {0,0}
        };
        const double wetDryMix = 1.;
        const double masterGain = 1.;
        
        const std::vector<double> correctOutput1{0,4,7,5};
        const std::vector<double> correctOutput2{3,1,0,0};
        
        FeedbackDelayNetwork fdn(&input, inputGains, delayTimes, feedbackMatrix, delayMixdownGains, wetDryMix, masterGain);
        
        GraphManager graphManager(&fdn);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        {
            const auto output = graphManager.out();
            assert(areEqual(output, correctOutput1, THRESHOLD));
        }
        {
            const auto output = graphManager.out();
            assert(areEqual(output, correctOutput2, THRESHOLD));
        }
    }
    {
        // 1-sample delay and 2-sample delay, plus feedback
        const double sampleRate = 48000;
        
        LookupTableNew inputTable{std::vector<double>{4,3,2,1}};
        const size_t framesPerBuffer = inputTable.size();
        TabPlay input{&inputTable,false};
        
        const std::vector<double> inputGains{1., 1.};
        const std::vector<double> delayTimes{1./sampleRate, 2./sampleRate};
        const std::vector<double> delayMixdownGains{1., 1.};
        const std::vector<std::vector<double>> feedbackMatrix
        {
            {2, 5},
            {3, 4}
        };
        const double wetDryMix = 0.5;
        const double masterGain = 2.;
        // delay1[n] = 0 4 11 44 164 583 2131 7742
        // delay2[n] = 0 0 4 15 51 193 696 2521
        // out[n] = 4 7 17 60 215 776 2827 10263
        const std::vector<double> correctOutput1{4,7,17,60};
        const std::vector<double> correctOutput2{215,776,2827,10263};
        
        FeedbackDelayNetwork fdn(&input, inputGains, delayTimes, feedbackMatrix, delayMixdownGains, wetDryMix, masterGain);
        
        GraphManager graphManager(&fdn);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        {
            const auto output = graphManager.out();
            assert(areEqual(output, correctOutput1, THRESHOLD));
        }
        {
            const auto output = graphManager.out();
            assert(areEqual(output, correctOutput2, THRESHOLD));
        }
    }
    {
        // integer sample delays with two delay units
        const double sampleRate = 48000;
        
        LookupTableNew inputTable{std::vector<double>{1,0,0,0}};
        const size_t framesPerBuffer = inputTable.size();
        TabPlay input{&inputTable,false};

        const std::vector<double> inputGains{1/2., 1/2.};
        const std::vector<double> delayTimes{2./sampleRate, 3./sampleRate};
        const std::vector<double> delayMixdownGains{3,4};
        const std::vector<std::vector<double>> feedbackMatrix
        {
            {1.0, 0.5},
            {0.25, 2}
        };
        const double wetDryMix = 0.25;
        const double masterGain = 2.;
        // 1.5 0 0.75 1 0.75 0.625 2.75 0.71875

        const std::vector<double> correctOutput1{1.5, 0, 0.75, 1};
        const std::vector<double> correctOutput2{0.75, 0.625, 2.75, 0.71875};
        
        FeedbackDelayNetwork fdn(&input, inputGains, delayTimes, feedbackMatrix, delayMixdownGains, wetDryMix, masterGain);
        
        GraphManager graphManager(&fdn);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        {
            const auto output = graphManager.out();
            assert(areEqual(output, correctOutput1, THRESHOLD));
        }
        {
            const auto output = graphManager.out();
            assert(areEqual(output, correctOutput2, THRESHOLD));
        }
    }
    {
        // generate examples. assuming integer delay.

        // two delay lines:
        // D1[n] = ig1*in[n-d1] + f11*D1[n-d1] + f12*D2[n-d1]
        // D2[n] = ig2*in[n-d2] + f21*D1[n-d2] + f22*D2[n-d2]
        // out[n] = mg * (dg * in[n] + wg * (og1*D1[n] + og2*D2[n]))
        
        // D is for delay.
        // fij is the feedback gain for the output from the jth delay.
        // to be fed into the ith delay.
        // ig is input gain.
        // og is output gain.
        // dg is dry gain. wg is wet gain.
        // di is the delay value in samples for Di, the ith delay.
        
        /*
        std::vector<double> input{4,3,2,1,0,0,0,0};
        const std::vector<double> inputGains{1., 1.};
        //const std::vector<double> delayTimes{1./sampleRate, 2./sampleRate};
        const std::vector<long> delayTimesInSamples{1, 2};
        const std::vector<double> delayMixdownGains{1., 1.};
        const std::vector<std::vector<double>> feedbackMatrix
        {
            {2, 5},
            {3, 4}
        };
        const double wetDryMix = 0.5;
        const double masterGain = 2.;
        // 4 7 17 60 215 776 2827 10263
         */
        
        /*
        std::vector<double> input{1,0,0,0,0,0,0,0};
        const std::vector<double> inputGains{1/2., 1/2.};
        //const std::vector<double> delayTimes{1./sampleRate, 2./sampleRate};
        const std::vector<long> delayTimesInSamples{2,3};
        const std::vector<double> delayMixdownGains{3,4};
        const std::vector<std::vector<double>> feedbackMatrix
        {
            {1.0, 0.5},
            {0.25, 2}
        };
        const double wetDryMix = 0.25;
        const double masterGain = 2.;
        // 1.5 0 0.75 1 0.75 0.625 2.75 0.71875

        std::vector<std::vector<double>> delayOuts(delayTimesInSamples.size());
        for( auto & eachDelayOut : delayOuts )
        {
            eachDelayOut = std::vector<double>(input.size(),0);
        }
        std::vector<double> out(input.size(),0);
        
        
        // for each sample
        for(size_t n=0; n<input.size(); ++n)
        {
            double wetMixdown = 0;

            // for each delay
            for(size_t i=0; i<delayTimesInSamples.size(); ++i)
            {
                const long delayedIndex = static_cast<long>(n) - delayTimesInSamples[i]; // size_t - long
                double total = 0;
                
                // nothing to do unless index >= 0
                if(delayedIndex >= 0)
                {
                    total += inputGains[i] * input[delayedIndex];
                    // for each delay history, compute contribution
                    auto const & feedbackVector = feedbackMatrix[i];
                    for(size_t h=0; h<delayTimesInSamples.size(); ++h)
                    {
                        total += feedbackVector[h] * delayOuts[h][delayedIndex];
                    }
                }

                delayOuts[i][n] = total;
                wetMixdown += total * delayMixdownGains[i];
            }

            out[n] = masterGain * ((1.-wetDryMix) * input[n] + wetDryMix * wetMixdown);
        }
        for(auto & eachSample : out) std::cout << eachSample << " ";
        std::cout << std::endl;
         */
    }
}



#endif
