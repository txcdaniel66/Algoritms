#ifndef DATAGENERATOR_H
#define DATAGENERATOR_H

#include <string>
#include <vector>
#include <random>
#include <ctime>
#include <algorithm>
#include <numeric>
#include "stat.h"

using namespace std;

class DataGenerator {
private:
    static default_random_engine& getGenerator() {
        static default_random_engine generator(static_cast<unsigned int>(time(0)));
        return generator;
    }

public:
    static double randomDouble(double min, double max) {
        uniform_real_distribution<double> distribution(min, max);
        return distribution(getGenerator());
    }

    static int randomInt(int min, int max) {
        uniform_int_distribution<int> distribution(min, max);
        return distribution(getGenerator());
    }

    // Удалены все методы generateXXX(), так как данные теперь берутся из файлов
};

#endif