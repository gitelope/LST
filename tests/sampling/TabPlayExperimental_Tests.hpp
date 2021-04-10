
#ifndef TabPlayExperimental_Tests_hpp
#define TabPlayExperimental_Tests_hpp

#include "lst/LookupTable.hpp"
#include "lst/TabPlayExperimental.hpp"
#include "lst/GraphManager.hpp"

void TestTabPlayExperimental(TestLog & log)
{
    auto a = std::vector<double>{1,2,3,4};
    
    const double sampleRate = 1; // arbitrary choice. use same rate for SampleTable.
    const size_t framesPerBuffer = a.size();

	const double gain = 1;
    
    lst::LookupTable table(a, sampleRate, lst::InterpolationStrategy::linear);
	{
		// gain
		const double gain = 2;
		const auto correctOutput = std::vector<double>{2,4,6,8};
		const bool repeat = false; //one shot
		const double startTimeInSeconds = 0;
		const double stopTimeInSeconds = -1; // no stop time

		lst::TabPlayExperimental tabPlay(table,gain,repeat,startTimeInSeconds,stopTimeInSeconds);
		lst::GraphManager graphManager(tabPlay);
		graphManager.PrepareToPlay(sampleRate,framesPerBuffer);

		auto output = graphManager.out();

		log.Record(areEqual(output, correctOutput, THRESHOLD), "TabPlayExperimental - gain");
	}
    {
        // one shot (so zeros after table runs out)
        const auto correctOutput = std::vector<double>{1,2,3,4,0,0,0,0};
        const bool repeat = false; //one shot
        const double startTimeInSeconds = 0;
        const double stopTimeInSeconds = -1; // no stop time

        lst::TabPlayExperimental tabPlay(table,gain,repeat,startTimeInSeconds,stopTimeInSeconds);
        lst::GraphManager graphManager(tabPlay);
        graphManager.PrepareToPlay(sampleRate,framesPerBuffer);
        
        auto output = graphManager.out();
        const auto output2 = graphManager.out();
        output.insert(output.end(), output2.begin(), output2.end());

        log.Record(areEqual(output, correctOutput, THRESHOLD), "TabPlayExperimental - output silence after table runs out");
    }
    {
        // one shot (so zeros after table runs out)
        const auto correctOutput = std::vector<double>{0,0,0,1, 2,3,4,0};
        const bool repeat = false; //one shot
        const double startTimeInSeconds = 3./sampleRate;
        const double stopTimeInSeconds = -1; // no stop time

        lst::TabPlayExperimental tabPlay(table,gain,repeat,startTimeInSeconds,stopTimeInSeconds);
        lst::GraphManager graphManager(tabPlay);
        graphManager.PrepareToPlay(sampleRate,framesPerBuffer);
        
        auto output = graphManager.out();
        const auto output2 = graphManager.out();
        output.insert(output.end(), output2.begin(), output2.end());
        
        log.Record(areEqual(output, correctOutput, THRESHOLD), "TabPlayExperimental - delayed start. silence before and after.");
    }
    {
        // one shot cut short
        const auto correctOutput = std::vector<double>{0,0,0,1, 2,3,0,0};
        const bool repeat = false; //one shot
        const double startTimeInSeconds = 3./sampleRate;
        const double stopTimeInSeconds = 6./sampleRate;

        lst::TabPlayExperimental tabPlay(table,gain,repeat,startTimeInSeconds,stopTimeInSeconds);
        lst::GraphManager graphManager(tabPlay);
        graphManager.PrepareToPlay(sampleRate,framesPerBuffer);
        
        auto output = graphManager.out();
        const auto output2 = graphManager.out();
        output.insert(output.end(), output2.begin(), output2.end());
        
        log.Record(areEqual(output, correctOutput, THRESHOLD), "TabPlayExperimental - delayed start. early end.");
    }
    {
        // looping
        const auto correctOutput = std::vector<double>{1,2,3,4,1,2,3,4};
        const bool repeat = true;
        const double startTimeInSeconds = 0;
        const double stopTimeInSeconds = -1; // no stop time

        lst::TabPlayExperimental tabPlay(table,gain,repeat,startTimeInSeconds,stopTimeInSeconds);
        lst::GraphManager graphManager(tabPlay);
        graphManager.PrepareToPlay(sampleRate,framesPerBuffer);
        
        auto output = graphManager.out();
        const auto output2 = graphManager.out();
        output.insert(output.end(), output2.begin(), output2.end());
        
        log.Record(areEqual(output, correctOutput, THRESHOLD), "TabPlayExperimental - test looping");
    }
    {
        // looping
        // start playing at t = 0 with stop at t = 6 samples
        const auto correctOutput = std::vector<double>{1,2,3,4,1,2,0,0};
        const bool repeat = true;
        const double startTimeInSeconds = 0;
        const double stopTimeInSeconds = 6./sampleRate;

        lst::TabPlayExperimental tabPlay(table,gain,repeat,startTimeInSeconds,stopTimeInSeconds);
        lst::GraphManager graphManager(tabPlay);
        graphManager.PrepareToPlay(sampleRate,framesPerBuffer);
        
        auto output = graphManager.out();
        const auto output2 = graphManager.out();
        output.insert(output.end(), output2.begin(), output2.end());
        
        log.Record(areEqual(output, correctOutput, THRESHOLD), "TabPlayExperimental - looping with early end");
    }
    {
        // looping
        // start playing at t = 2 samples with stop at t = 11 samples
        const auto correctOutput = std::vector<double>{0,0,1,2, 3,4,1,2, 3,4,1,0};
        const bool repeat = true;
        const double startTimeInSeconds = 2./sampleRate;
        const double stopTimeInSeconds = 11./sampleRate;

        lst::TabPlayExperimental tabPlay(table,gain,repeat,startTimeInSeconds,stopTimeInSeconds);
        lst::GraphManager graphManager(tabPlay);
        graphManager.PrepareToPlay(sampleRate,framesPerBuffer);
        
        auto output = graphManager.out();
        const auto output2 = graphManager.out();
        const auto output3 = graphManager.out();
        output.insert(output.end(), output2.begin(), output2.end());
        output.insert(output.end(), output3.begin(), output3.end());
        
        log.Record(areEqual(output, correctOutput, THRESHOLD), "TabPlayExperimental - delayed looping with early end");
    }
    {
        // looping
        // start playing at t = 5 with stop at t = 11 samples
        const auto correctOutput = std::vector<double>{0,0,0,0, 0,1,2,3, 4,1,2,0};
        const bool repeat = true;
        const double startTimeInSeconds = 5./sampleRate;
        const double stopTimeInSeconds = 11./sampleRate;

        lst::TabPlayExperimental tabPlay(table,gain,repeat,startTimeInSeconds,stopTimeInSeconds);
        lst::GraphManager graphManager(tabPlay);
        graphManager.PrepareToPlay(sampleRate,framesPerBuffer);

        auto output = graphManager.out();
        const auto output2 = graphManager.out();
        const auto output3 = graphManager.out();
        output.insert(output.end(), output2.begin(), output2.end());
        output.insert(output.end(), output3.begin(), output3.end());
        
        log.Record(areEqual(output, correctOutput, THRESHOLD), "TabPlayExperimental - (even more) delayed looping with early end");
    }
}

#endif
