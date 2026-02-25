#ifndef OBSERVABLES_H
#define OBSERVABLES_H

#include <vector>
#include "System.h"

class Observables {
public:
    std::vector<double> eta_c_hist;

    Observables(int bins);

    void sample(const System &sys);
};

#endif
