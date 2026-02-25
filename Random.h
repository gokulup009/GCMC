#ifndef RANDOM_H
#define RANDOM_H

#include <random>

class Random {
private:
    std::mt19937 gen;
    std::uniform_real_distribution<double> uni;

public:
    Random(unsigned seed = 12345)
        : gen(seed), uni(0.0, 1.0) {}

    double uniform() { return uni(gen); }

    int randint(int max) {
        std::uniform_int_distribution<int> dist(0, max - 1);
        return dist(gen);
    }
};

#endif
