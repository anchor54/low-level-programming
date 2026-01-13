#include "random_number_generator.h"

#include <iostream>
#include <random>

// Global random engine (seeded once)
std::random_device rd;
std::mt19937 gen(rd());

// Generate a random integer in [min, max]
int randomInt(int min, int max)
{
    std::uniform_int_distribution<int> dist(min, max);
    return dist(gen);
}

// Generate a random double in [min, max)
double randomDouble(double min, double max)
{
    std::uniform_real_distribution<double> dist(min, max);
    return dist(gen);
}