#include "Processing.h"
#include <thread>

Timer::Timer() : startTime(std::chrono::high_resolution_clock::now()) {}
void Timer::reset() { startTime = std::chrono::high_resolution_clock::now(); }
double Timer::elapsedMs() const {
    auto endTime = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> diff = endTime - startTime;
    return diff.count();
}

IntArray DishProcessor::filterSequential(const DishArray& source, const char* product) {
    IntArray result;
    for (int i = 0; i < source.getSize(); ++i) {
        if (!source.get(i).containsProduct(product)) {
            result.add(i);
        }
    }
    return result;
}

IntArray DishProcessor::filterParallel(const DishArray& source, const char* product, int threadCount) {
    if (threadCount <= 0) threadCount = 1;
    if (threadCount > source.getSize()) threadCount = source.getSize();
    if (threadCount == 0) return IntArray();

    IntArray* partialResults = new IntArray[threadCount];
    std::thread* threads = new std::thread[threadCount];
    int* starts = new int[threadCount];
    int* counts = new int[threadCount];

    int baseChunk = source.getSize() / threadCount;
    int remainder = source.getSize() % threadCount;

    int offset = 0;
    for (int t = 0; t < threadCount; ++t) {
        starts[t] = offset;
        counts[t] = baseChunk + (t < remainder ? 1 : 0);
        offset += counts[t];
    }

    for (int t = 0; t < threadCount; ++t) {
        int start = starts[t];
        int count = counts[t];
        IntArray* pResult = &partialResults[t];
        threads[t] = std::thread([start, count, &source, product, pResult]() {
            for (int i = start; i < start + count; ++i) {
                if (!source.get(i).containsProduct(product)) {
                    pResult->add(i);
                }
            }
        });
    }

    for (int t = 0; t < threadCount; ++t) {
        threads[t].join();
    }

    IntArray result;
    for (int t = 0; t < threadCount; ++t) {
        for (int i = 0; i < partialResults[t].getSize(); ++i) {
            result.add(partialResults[t].get(i));
        }
    }

    delete[] threads;
    delete[] partialResults;
    delete[] starts;
    delete[] counts;

    return result;
}