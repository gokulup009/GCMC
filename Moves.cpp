#include "Moves.h"
#include <cmath>

GCMCMoves::GCMCMoves(double muc, double mup, double beta_)
    : mu_c(muc), mu_p(mup), beta(beta_) {}

bool GCMCMoves::insert_colloid(System &sys,
                               const PotentialParams &pot) {
    Particle c;
    c.type = COLLOID;
    c.x = rng.uniform() * sys.L;
    c.y = rng.uniform() * sys.L;
    c.z = rng.uniform() * sys.L;

    double dU = sys.deltaU_insert_colloid(c, pot);
    int Nc = sys.colloids.size();

    double acc = sys.volume / (Nc + 1)
               * std::exp(beta * mu_c - beta * dU);

    if (rng.uniform() < acc) {
        sys.colloids.push_back(c);
        return true;
    }
    return false;
}

bool GCMCMoves::delete_colloid(System &sys) {
    int Nc = sys.colloids.size();
    if (Nc == 0) return false;

    int i = rng.randint(Nc);
    double acc = Nc / sys.volume * std::exp(-beta * mu_c);

    if (rng.uniform() < acc) {
        sys.colloids.erase(sys.colloids.begin() + i);
        return true;
    }
    return false;
}

bool GCMCMoves::insert_polymer(System &sys,
                               const PotentialParams &pot) {
    Particle p;
    p.type = POLYMER;
    p.x = rng.uniform() * sys.L;
    p.y = rng.uniform() * sys.L;
    p.z = rng.uniform() * sys.L;

    double dU = sys.deltaU_insert_polymer(p, pot);
    int Np = sys.polymers.size();

    double acc = sys.volume / (Np + 1)
               * std::exp(beta * mu_p - beta * dU);

    if (rng.uniform() < acc) {
        sys.polymers.push_back(p);
        return true;
    }
    return false;
}

bool GCMCMoves::delete_polymer(System &sys) {
    int Np = sys.polymers.size();
    if (Np == 0) return false;

    int i = rng.randint(Np);
    double acc = Np / sys.volume * std::exp(-beta * mu_p);

    if (rng.uniform() < acc) {
        sys.polymers.erase(sys.polymers.begin() + i);
        return true;
    }
    return false;
}
