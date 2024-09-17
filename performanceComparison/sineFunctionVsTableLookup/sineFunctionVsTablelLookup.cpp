
#include <vector>
#include <cmath>
#include <random>
#include <chrono>
#include <iostream>
#include <numeric>
#include <Buffer.hpp>
#include <sampling/LookupTable.hpp>

int main ()
{
    const int N {1000000000};

    const int tableSize {1024};

    std::random_device rd;  //Will be used to obtain a seed for the random number engine
    std::mt19937 twister(rd()); //Standard mersenne_twister_engine seeded with rd()

    double sum = 0; // used to ensure optimizer doesn't ruin the benchmark
    {
        // sin() function call
        // generate a series of N angles to be passed as args to sin()
        // (wrapped or unwrapped? try wrapped first.)
        lst::Buffer angles (N);
        std::uniform_real_distribution<> uniform_0_to_2pi (0, 2. * M_PI);
        for (auto & angle : angles)
        {
            angle = uniform_0_to_2pi(twister);
        }

        lst::Buffer result (N);
        // benchmark this section
        auto start = std::chrono::steady_clock::now();
        for (int n = 0; n < N; ++n)
        {
            result[n] = sin(angles[n]);
        }
        auto end = std::chrono::steady_clock::now();
        auto diff = end - start;
        std::cout << "\nsin(): " << std::chrono::duration <double, std::milli> (diff).count()/1000. << " s" << "  <-- When first run after compilation, this value is significantly higher than in subsequent runs." << std::endl;

        sum += std::accumulate (result.begin(), result.end(), 0.);
    }
    // table lookup
    auto interpolationStrategies = std::vector<lst::InterpolationStrategy>
    {
        lst::InterpolationStrategy::linear,
        lst::InterpolationStrategy::hermite
    };
    for(auto const & strategy : interpolationStrategies)
    {
        // construct sine lookup table
        const double twoPi = 2. * M_PI;
        lst::Buffer waveTable (tableSize);
        for (int n = 0;  n < tableSize; ++n)
        {
            waveTable[n] = sin(twoPi * n/tableSize);
        }
        auto lookupTable = lst::LookupTable (waveTable,strategy);

        lst::Buffer phases (N);
        std::uniform_real_distribution<> uniform_0_to_1 (0.,1.);
        for(auto & phase : phases)
        {
            phase = uniform_0_to_1(twister);
        }

        lst::Buffer result (N);
        // benchmark this section
        auto start = std::chrono::steady_clock::now();
        for (int n = 0; n < N; ++n)
        {
            // phase should be [0, 1)
            result[n] = lookupTable.amplitudeViaPhase (phases[n]);
        }
        auto end = std::chrono::steady_clock::now();
        auto diff = end - start;
        std::cout << "table lookup (" << (strategy == lst::InterpolationStrategy::linear?"linear":"hermite") << "): " << std::chrono::duration <double, std::milli> (diff).count()/1000. << " s" << std::endl;

        sum += std::accumulate (result.begin(), result.end(), 0.);
    }

    std::cout << std::endl << sum  << " <-- computed to ensure optimizer doesn't ruin the benchmark\n"  << std::endl;
    return 0;
}
