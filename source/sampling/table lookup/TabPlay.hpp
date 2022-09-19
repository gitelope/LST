
#ifndef LST_TabPlay_hpp
#define LST_TabPlay_hpp

#include <vector>
#include <memory>
#include "../LookupTable.hpp"
#include "../../Source.hpp"

namespace lst
{

class TabPlay: public Source
{
public:

	TabPlay (LookupTable const & table, bool repeat);
    
    // Source interface
    void Render (long long time, size_t samplesRequested) override;
	std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    // Source
    
private:

    LookupTable const & wavetable;
    std::size_t sampleIndex {0};
    std::vector<double> buffer;
    bool repeat;
};

} // namespace lst

#endif
