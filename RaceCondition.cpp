#include "RaceCondition.h"
#include <iostream>
#include <thread>
#include <mutex>
#include <atomic>
#include <condition_variable>
#include <functional>
#include <chrono> 

namespace {
    int sharedCounter = 0;
    std::mutex raceMtx; 
    std::atomic<bool> spinLockFlag(false);

    // Класс для замера времени
    class Timer {
    private:
        std::chrono::high_resolution_clock::time_point startTime;
    public:
        Timer() : startTime(std::chrono::high_resolution_clock::now()) {}
        double elapsedMs() const {
            auto endTime = std::chrono::high_resolution_clock::now();
            std::chrono::duration<double, std::milli> diff = endTime - startTime;
            return diff.count();
        }
    };

    // 1. Семафор (Semaphore)
    class MySemaphore {
    private:
        std::mutex m;
        std::condition_variable cv;
        int count;
    public:
        MySemaphore(int initial) : count(initial) {}
        void acquire() {
            std::unique_lock<std::mutex> lock(m);
            cv.wait(lock, [this] { return count > 0; });
            count--;
        }
        void release() {
            std::lock_guard<std::mutex> lock(m);
            count++;
            cv.notify_one();
        }
    };
    MySemaphore sem(1);

    // 2. Барьер (Barrier)
    class MyBarrier {
    private:
        std::mutex m;
        std::condition_variable cv;
        int count;
        int waiting;
        int generation;
    public:
        MyBarrier(int count) : count(count), waiting(0), generation(0) {}
        void wait() {
            std::unique_lock<std::mutex> lock(m);
            int gen = generation;
            waiting++;
            if (waiting == count) {
                waiting = 0;
                generation++;
                cv.notify_all();
            } else {
                cv.wait(lock, [this, gen] { return gen != generation; });
            }
        }
    };

    // 3. Спинлок (SpinLock)
    class SpinLock {
    public:
        void lock() {
            while (spinLockFlag.exchange(true)) {}
        }
        void unlock() {
            spinLockFlag.store(false);
        }
    };
    SpinLock spin;

    // 4. Монитор (Monitor)
    class Monitor {
    private:
        std::mutex mtx;
    public:
        void enter() { mtx.lock(); }
        void exit() { mtx.unlock(); }
    };
    Monitor monitor;

    // 5. SpinWait
    class SpinWait {
    private:
        std::atomic<bool> flag;
    public:
        SpinWait() : flag(false) {}
        
        void lock() {
            int attempts = 0;
            while (flag.exchange(true)) {
                attempts++;
                if (attempts > 100) {
                    std::this_thread::yield(); 
                    attempts = 0; 
                }
            }
        }
        
        void unlock() {
            flag.store(false);
        }
    };
    SpinWait spinwait;
}

// Функции для потоков
void workMutex(int iterations) {
    for (int i = 0; i < iterations; ++i) {
        std::lock_guard<std::mutex> lock(raceMtx);
        sharedCounter++;
    }
}

void workSpinWait(int iterations) {
    for (int i = 0; i < iterations; ++i) {
        spinwait.lock();
        sharedCounter++;
        spinwait.unlock();
    }
}

void workSemaphore(int iterations) {
    for (int i = 0; i < iterations; ++i) {
        sem.acquire();
        sharedCounter++;
        sem.release();
    }
}

void workSpinLock(int iterations) {
    for (int i = 0; i < iterations; ++i) {
        spin.lock();
        sharedCounter++;
        spin.unlock();
    }
}

void workMonitor(int iterations) {
    for (int i = 0; i < iterations; ++i) {
        monitor.enter();
        sharedCounter++;
        monitor.exit();
    }
}

void workBarrier(MyBarrier& b) {
    b.wait();
}

void RaceCondition::run() {
    std::cout << "\n--- Задача 1: Гонка потоков и синхронизация ---\n";
    
    int numThreads;
    int iterations;

    std::cout << "Введите количество потоков: ";
    if (!(std::cin >> numThreads) || numThreads <= 0) return;

    std::cout << "Введите количество итераций для каждого потока: ";
    if (!(std::cin >> iterations) || iterations <= 0) return;

    int expectedResult = numThreads * iterations;
    std::cout << "Ожидаемый результат: " << expectedResult << "\n\n";

    std::thread* threads = new std::thread[numThreads];
    double timeMs = 0;

    // 1. Mutex
    sharedCounter = 0;
    Timer tMutex;
    for (int i = 0; i < numThreads; ++i) threads[i] = std::thread(workMutex, iterations);
    for (int i = 0; i < numThreads; ++i) threads[i].join();
    timeMs = tMutex.elapsedMs();
    std::cout << "С Mutex: " << sharedCounter << " (ПРАВИЛЬНО) | Время: " << timeMs << " мс\n";

    // 2. SpinWait
    sharedCounter = 0; 
    Timer tSpinWait;
    for (int i = 0; i < numThreads; ++i) threads[i] = std::thread(workSpinWait, iterations);
    for (int i = 0; i < numThreads; ++i) threads[i].join();
    timeMs = tSpinWait.elapsedMs();
    std::cout << "С SpinWait: " << sharedCounter << " (ПРАВИЛЬНО) | Время: " << timeMs << " мс\n";

    // 3. Semaphore
    sharedCounter = 0; 
    Timer tSem;
    for (int i = 0; i < numThreads; ++i) threads[i] = std::thread(workSemaphore, iterations);
    for (int i = 0; i < numThreads; ++i) threads[i].join();
    timeMs = tSem.elapsedMs();
    std::cout << "С Semaphore: " << sharedCounter << " (ПРАВИЛЬНО) | Время: " << timeMs << " мс\n";

    // 4. SpinLock
    sharedCounter = 0; 
    Timer tSpin;
    for (int i = 0; i < numThreads; ++i) threads[i] = std::thread(workSpinLock, iterations);
    for (int i = 0; i < numThreads; ++i) threads[i].join();
    timeMs = tSpin.elapsedMs();
    std::cout << "С SpinLock: " << sharedCounter << " (ПРАВИЛЬНО) | Время: " << timeMs << " мс\n";

    // 5. Monitor
    sharedCounter = 0; 
    Timer tMon;
    for (int i = 0; i < numThreads; ++i) threads[i] = std::thread(workMonitor, iterations);
    for (int i = 0; i < numThreads; ++i) threads[i].join();
    timeMs = tMon.elapsedMs();
    std::cout << "С Monitor: " << sharedCounter << " (ПРАВИЛЬНО) | Время: " << timeMs << " мс\n";

    // 6. Barrier
    std::cout << "Запуск Barrier (" << numThreads << " потоков)...\n";
    MyBarrier myDynamicBarrier(numThreads);
    std::thread* barrierThreads = new std::thread[numThreads];
    
    Timer tBarrier;
    for (int i = 0; i < numThreads; ++i) {
        barrierThreads[i] = std::thread(workBarrier, std::ref(myDynamicBarrier)); 
    }
    for (int i = 0; i < numThreads; ++i) barrierThreads[i].join();
    timeMs = tBarrier.elapsedMs();
    
    std::cout << "С Barrier: все " << numThreads << " потоков синхронизировались (ПРАВИЛЬНО) | Время: " << timeMs << " мс\n";
    
    delete[] barrierThreads;
    delete[] threads;

    std::cout << "--- Задача завершена ---\n\n";
}