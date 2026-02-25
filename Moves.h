#ifndef MOVES_H
#define MOVES_H

#include "System.h"
#include "Random.h"

class GCMCMoves {
public:
    double mu_c;
    double mu_p;
    double beta;

    Random rng;

    GCMCMoves(double muc, double mup, double beta_);

    bool insert_colloid(System &sys, const PotentialParams &pot);
    bool delete_colloid(System &sys);

    bool insert_polymer(System &sys, const PotentialParams &pot);
    bool delete_polymer(System &sys);
};

#endif
