#include "Observables.h"
#include <cmath>

Observables::Observables(int bins) {
    eta_c_hist.resize(bins, 0.0);
}

void Observables::sample(const System &sys) {
    double Nc = sys.colloids.size();
    double eta_c = Nc * M_PI / (6.0 * sys.volume);

    int bin = int(eta_c * eta_c_hist.size());
    if (bin >= 0 && bin < (int)eta_c_hist.size())
        eta_c_hist[bin] += 1.0;
}
