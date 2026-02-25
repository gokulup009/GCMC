#ifndef POTENTIAL_H
#define POTENTIAL_H

#include <cmath>

struct PotentialParams {
    double sigma_cc = 1.0;
    double sigma_pp = 0.8;
    double sigma_cp = 0.9;

    double epsilon_cc = 1.0;
    double epsilon_cp = 1.0;
    double epsilon_pp = 0.0;   // soft AO model
};

inline double wca(double r2, double sigma, double epsilon) {
    double rc = std::pow(2.0, 1.0 / 6.0) * sigma;
    if (r2 >= rc * rc) return 0.0;

    double invr2 = (sigma * sigma) / r2;
    double inv6 = invr2 * invr2 * invr2;
    double inv12 = inv6 * inv6;

    return 4.0 * epsilon * (inv12 - inv6 + 0.25);
}

#endif
