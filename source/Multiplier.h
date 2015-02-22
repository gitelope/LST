#ifndef MULTIPLIER_H
#define MULTIPLIER_H

#include "Source.h"
#include <vector>
#include <memory>

class Multiplier : public Source{
public:
    
	Multiplier(std::shared_ptr<Source> & A,
               std::shared_ptr<Source> & B,
               std::size_t framesPerBuffer);
    
    //Source interface
	std::vector<double> const & out();
    void ResetVisitedStatus();
    //end Source
    
private:
    
    std::shared_ptr<Source> sourceA;
    std::shared_ptr<Source> sourceB;
    std::vector<double> buffer;
    bool alreadyVisited;
    
	void Multiply(std::vector<double> const & A, std::vector<double> const & B);
};

#endif
