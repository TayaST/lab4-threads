#ifndef APP_H
#define APP_H

#include "Domain.h"

class DataGenerator {
public:
    static const char* getProductName(int index);
    static int getProductTypes();
    static Dish createRandomDish(int index);
    static DishArray createRandomDishArray(int count);
};

class ConsoleView {
public:
    static void printHeader(int dishCount, int threadCount, const char* targetProduct);
    static void printTiming(double timeSeq, double timePar);
    static void printCorrectness(bool correct);
    static void printDishes(const DishArray& original, const IntArray& result, const char* title, int maxShow);
};

#endif