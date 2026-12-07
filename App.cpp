#include "App.h"
#include <iostream>
#include <cstdlib>

static const char* PRODUCT_NAMES[] = {
    "Мука", "Сахар", "Соль", "Молоко", "Яйца",
    "Мясо", "Рис", "Картофель", "Масло", "Лук"
};
static const int PRODUCT_TYPES = 10;

const char* DataGenerator::getProductName(int index) {
    if (index < 0 || index >= PRODUCT_TYPES) return nullptr;
    return PRODUCT_NAMES[index];
}

int DataGenerator::getProductTypes() { return PRODUCT_TYPES; }

static char* makeDishName(int index) {
    char* name = new char[32];
    name[0] = 'B'; name[1] = 'L'; name[2] = 'D'; name[3] = '_';

    int tmp = index;
    int digits = 0;
    if (tmp == 0) digits = 1;
    while (tmp > 0) { tmp /= 10; ++digits; }

    name[4 + digits] = '\0';
    tmp = index;
    for (int d = digits - 1; d >= 0; --d) {
        name[4 + d] = '0' + (tmp % 10);
        tmp /= 10;
    }
    return name;
}

Dish DataGenerator::createRandomDish(int index) {
    char* dishName = makeDishName(index);

    int count = 1 + rand() % 5;
    const char** selected = new const char*[count];
    
    int chosenCount = 0;
    while (chosenCount < count) {
        int randomIndex = rand() % PRODUCT_TYPES;
        const char* candidate = PRODUCT_NAMES[randomIndex];

        bool isDuplicate = false;
        for (int i = 0; i < chosenCount; ++i) {
            int j = 0;
            bool same = true;
            while (candidate[j] && selected[i][j]) {
                if (candidate[j] != selected[i][j]) { same = false; break; }
                ++j;
            }
            if (candidate[j] != selected[i][j]) same = false;

            if (same) {
                isDuplicate = true;
                break;
            }
        }

        if (!isDuplicate) {
            selected[chosenCount] = candidate;
            chosenCount++;
        }
    }

    Dish dish(dishName, selected, count);
    delete[] dishName;
    delete[] selected;
    return dish;
}

DishArray DataGenerator::createRandomDishArray(int count) {
    DishArray arr;
    for (int i = 0; i < count; ++i) {
        arr.add(createRandomDish(i));
    }
    return arr;
}

void ConsoleView::printHeader(int dishCount, int threadCount, const char* targetProduct) {
    std::cout << "Размер массива блюд: " << dishCount << "\n";
    std::cout << "Количество потоков: " << threadCount << "\n";
    std::cout << "Искомый продукт П: " << targetProduct << "\n\n";
}

void ConsoleView::printTiming(double timeSeq, double timePar) {
    std::cout << "Время последовательной обработки: " << timeSeq << " мс\n";
    std::cout << "Время параллельной обработки:     " << timePar << " мс\n";
    if (timePar > 0.0) {
        std::cout << "Ускорение: " << (timeSeq / timePar) << "x\n";
    }
    std::cout << "\n";
}

void ConsoleView::printCorrectness(bool correct) {
    std::cout << "Результаты совпадают: " << (correct ? "ДА" : "НЕТ") << "\n\n";
}

void ConsoleView::printDishes(const DishArray& original, const IntArray& result, const char* title, int maxShow) {
    int show = result.getSize() < maxShow ? result.getSize() : maxShow;
    std::cout << title << " (всего: " << result.getSize() << ", показано: " << show << "):\n";
    for (int i = 0; i < show; ++i) {
        int idx = result.get(i);
        const Dish& d = original.get(idx);
        
        std::cout << "  " << d.getName() << " [";
        for (int j = 0; j < d.getProductCount(); ++j) {
            std::cout << d.getProduct(j).getName();
            if (j < d.getProductCount() - 1) std::cout << ", ";
        }
        std::cout << "]\n";
    }
}