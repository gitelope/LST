
#ifndef WaveformGenerator_h
#define WaveformGenerator_h

#include <cmath>
#include <vector>
#include <memory>
#include "WritableTable.h"


class WaveformGenerator {

public:
    enum class Shapes{SINE, INVERTED_SINE, COSINE, INVERTED_COSINE};
    static void Generate(Shapes shape, WritableTable & buffer)
    {
        switch (shape)
        {
            case Shapes::SINE:
                GenerateSineTable(buffer); break;
            case Shapes::COSINE:
                GenerateCosineTable(buffer); break;
            case Shapes::INVERTED_SINE:
                GenerateInvertedSineTable(buffer); break;
            case Shapes::INVERTED_COSINE:
                GenerateInvertedCosineTable(buffer); break;
            default: break;
        }
    }

private:
    static void GenerateCosineTable(WritableTable & buffer)
    {
        const std::size_t length = buffer.size();
        const double lengthDoublePrecision = length;
        
        for(std::size_t frame=0; frame<length; frame++ )
        {
            const double phase = frame/lengthDoublePrecision;
            buffer.WriteSample(frame, cos(2.*M_PI * phase));
        }
    }
    static void GenerateInvertedCosineTable(WritableTable & buffer)
    {
        const std::size_t length = buffer.size();
        const double lengthDoublePrecision = length;
        
        for(std::size_t frame=0; frame<length; frame++ )
        {
            const double phase = frame/lengthDoublePrecision;
            buffer.WriteSample(frame, -cos(2.*M_PI * phase));
        }
    }
    static void GenerateSineTable(WritableTable & buffer)
    {
        const std::size_t length = buffer.size();
        const double lengthDoublePrecision = length;

        for(std::size_t frame=0; frame<length; frame++)
        {
            const double phase = frame/lengthDoublePrecision;
            buffer.WriteSample(frame, sin(2.*M_PI * phase));
        }
    }
    static void GenerateInvertedSineTable(WritableTable & buffer)
    {
        const std::size_t length = buffer.size();
        const double lengthDoublePrecision = length;
        
        for(std::size_t frame=0; frame<length; frame++)
        {
            const double phase = frame/lengthDoublePrecision;
            buffer.WriteSample(frame, -sin(2.*M_PI * phase));
        }
    }
};

#endif
