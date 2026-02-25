#include <iostream>
#include "System.h"
#include "Moves.h"
#include "Observables.h"

int main() {
    double L = 9.0;
    double beta = 1.0;

    double mu_c = -1.0;
    double mu_p = -1.0;

    System sys(L);
    PotentialParams pot;
    GCMCMoves moves(mu_c, mu_p, beta);
    Observables obs(200);

    int sweeps = 200000;
    int trials_per_sweep = 100;

    for (int s = 0; s < sweeps; s++) {
        for (int t = 0; t < trials_per_sweep; t++) {
            double r = moves.rng.uniform();

            if (r < 0.25) moves.insert_colloid(sys, pot);
            else if (r < 0.50) moves.delete_colloid(sys);
            else if (r < 0.75) moves.insert_polymer(sys, pot);
            else moves.delete_polymer(sys);
        }

        if (s % 100 == 0)
            obs.sample(sys);
    }

    std::cout << "Nc = " << sys.colloids.size()
              << " Np = " << sys.polymers.size() << std::endl;
}
