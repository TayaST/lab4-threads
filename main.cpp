#include <iostream>
#include <cstdlib>
#include <ctime>
#include <limits>

#include "Domain.h"
#include "Processing.h"
#include "App.h"
#include "ReadersWriters.h"
#include "RaceCondition.h"

void runDishTask() {
    int dishCount;
    int threadCount;
    char targetProduct[100];

    std::cout << "Введите размер массива данных (количество блюд): ";
    std::cin >> dishCount;
    if (dishCount <= 0) return;

    std::cout << "Введите количество параллельных потоков: ";
    std::cin >> threadCount;
    if (threadCount <= 0) return;

    std::cout << "Введите искомый продукт П (например, Мука): ";
    std::cin >> targetProduct;

    std::cout << "\n";
    ConsoleView::printHeader(dishCount, threadCount, targetProduct);

    DishArray dishes = DataGenerator::createRandomDishArray(dishCount);

    Timer timerSeq;
    IntArray resultSeq = DishProcessor::filterSequential(dishes, targetProduct);
    double timeSeq = timerSeq.elapsedMs();

    Timer timerPar;
    IntArray resultPar = DishProcessor::filterParallel(dishes, targetProduct, threadCount);
    double timePar = timerPar.elapsedMs();

    ConsoleView::printTiming(timeSeq, timePar);

    bool correct = (resultSeq.getSize() == resultPar.getSize());
    if (correct) {
        for (int i = 0; i < resultSeq.getSize(); ++i) {
            if (resultSeq.get(i) != resultPar.get(i)) {
                correct = false;
                break;
            }
        }
    }
    ConsoleView::printCorrectness(correct);

    ConsoleView::printDishes(dishes, resultSeq, "Блюда без заданного продукта", 10);
    std::cout << "\n";
}


int main() {
    srand(static_cast<unsigned>(time(nullptr)));

    int choice;
    while (true) {
        std::cout << "=== ГЛАВНОЕ МЕНЮ ===\n";
        std::cout << "1. Гонка потоков и примитивы синхронизации\n";
        std::cout << "2. Многопоточная фильтрация блюд (Вариант 27)\n";
        std::cout << "3. Задача читателей-писателей (Вариант 3)\n";
        std::cout << "4. Выход\n";
        std::cout << "Выберите пункт: ";
        
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Некорректный ввод.\n\n";
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (choice == 1) {
            RaceCondition::run(); 
        } else if (choice == 2) {
            runDishTask();
        } else if (choice == 3) {
            ReadersWriters::run();
        } else if (choice == 4) {
            std::cout << "Выход из программы.\n";
            break;
        } else {
            std::cout << "Неверный пункт меню.\n\n";
        }
    }

    return 0;
}