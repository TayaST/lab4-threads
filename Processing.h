#ifndef PROCESSING_H
#define PROCESSING_H

#include "Domain.h"
#include <chrono>

class Timer {
private:
    std::chrono::high_resolution_clock::time_point startTime;
public:
    Timer();
    void reset();
    double elapsedMs() const;
};

class DishProcessor {
public:
    static IntArray filterSequential(const DishArray& source, const char* product);
    static IntArray filterParallel(const DishArray& source, const char* product, int threadCount);
};

#endif