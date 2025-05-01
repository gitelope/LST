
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
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
    std::vector<Source *> const & children() override;
    // Source

private:

    LookupTable const & wavetable;
    int sampleIndex {0};
    Buffer buffer;
    bool repeat;
    std::vector<Source *> children_ {};
};

} // namespace lst

#endif
