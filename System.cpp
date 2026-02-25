#include "System.h"
#include <cmath>

System::System(double L_) : L(L_), volume(L_ * L_ * L_) {}

void System::apply_pbc(double &x, double &y, double &z) const {
    if (x < 0) x += L;
    if (y < 0) y += L;
    if (z < 0) z += L;
    if (x >= L) x -= L;
    if (y >= L) y -= L;
    if (z >= L) z -= L;
}

double System::distance2(const Particle &a, const Particle &b) const {
    double dx = a.x - b.x;
    double dy = a.y - b.y;
    double dz = a.z - b.z;

    dx -= L * std::round(dx / L);
    dy -= L * std::round(dy / L);
    dz -= L * std::round(dz / L);

    return dx * dx + dy * dy + dz * dz;
}

double System::deltaU_insert_colloid(const Particle &c,
                                     const PotentialParams &pot) const {
    double dU = 0.0;

    for (const auto &c2 : colloids)
        dU += wca(distance2(c, c2),
                  pot.sigma_cc, pot.epsilon_cc);

    for (const auto &p : polymers)
        dU += wca(distance2(c, p),
                  pot.sigma_cp, pot.epsilon_cp);

    return dU;
}

double System::deltaU_insert_polymer(const Particle &p,
                                     const PotentialParams &pot) const {
    double dU = 0.0;

    for (const auto &c : colloids)
        dU += wca(distance2(p, c),
                  pot.sigma_cp, pot.epsilon_cp);

    // ε_pp = 0 → no pp contribution
    return dU;
}
