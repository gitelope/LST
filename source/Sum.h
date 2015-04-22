#ifndef ADDER_H
#define ADDER_H

#include <vector>
#include <memory>
#include "Source.h"
#include "BufferSizeObserver.h"

class Sum :  public Source, public BufferSizeObserver{
public:
	
    Sum(SharedSource & A, SharedSource & B,
          std::size_t framesPerBuffer);
    
    /* Source ABC */
	std::vector<double> const & out() override;
    void ResetVisitedStatus() override;
    /* end Source */

    /* BufferSizeObserver ABC */
    void SetFramesPerBuffer(std::size_t fpb) override;
    /* end BufferSizeObserver */
    
private:
	
    void Add(std::vector<double> const & A,
             std::vector<double> const & B);
    
    SharedSource sourceA;
    SharedSource sourceB;
    std::vector<double> buffer;
    bool alreadyVisited;
};

#endif
