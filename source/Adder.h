#ifndef ADDER_H
#define ADDER_H

#include <vector>
#include <memory>
#include "Source.h"

class Adder :  public Source{
public:
	
    Adder(SharedSource & A, SharedSource & B,
          std::size_t framesPerBuffer);
	std::vector<double> const & out() override;
    void ResetVisitedStatus() override;

private:
	
    void Add(std::vector<double> const & A,
             std::vector<double> const & B);
    
    SharedSource sourceA;
    SharedSource sourceB;
    std::vector<double> buffer;
    bool alreadyVisited;
};

#endif
