#ifndef SYSTEM_H
#define SYSTEM_H

#include <vector>
#include "Particle.h"
#include "Potential.h"

class System {
public:
    double L;
    double volume;

    std::vector<Particle> colloids;
    std::vector<Particle> polymers;

    System(double L_);

    void apply_pbc(double &x, double &y, double &z) const;
    double distance2(const Particle &a, const Particle &b) const;

    double deltaU_insert_colloid(const Particle &c,
                                 const PotentialParams &pot) const;

    double deltaU_insert_polymer(const Particle &p,
                                 const PotentialParams &pot) const;
};

#endif
