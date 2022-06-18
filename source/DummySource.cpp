
#include "DummySource.hpp"

namespace lst
{

void DummySource::Render (long long /*currentTimeInSamples*/, size_t /*samplesRequested*/)
{ throw std::logic_error(errorMessage); }
    
void DummySource::PrepareToPlay(double /*frameRate*/, std::size_t /*framesPerBuffer*/)
{ throw std::logic_error(errorMessage); }
    
std::vector<double> DummySource::out() const
{ throw std::logic_error(errorMessage); }
    
std::vector<Source *> DummySource::children()
{ throw std::logic_error(errorMessage); }
    
size_t DummySource::AddSelfToScheduleAndReturnRank(std::vector<std::vector<Source *>> & /*schedule*/, std::unordered_set<Source *> & /*alreadyVisited*/, std::unordered_map<Source *,size_t> & /*alreadyRanked*/)
{ throw std::logic_error(errorMessage); }


} // namespace lst
