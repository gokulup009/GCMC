#ifndef PARTICLE_H
#define PARTICLE_H

enum Species {
    COLLOID,
    POLYMER
};

struct Particle {
    double x, y, z;
    Species type;
};

#endif
