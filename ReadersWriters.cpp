#include "ReadersWriters.h"
#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <chrono>

namespace {
    std::mutex rwMtx;
    std::condition_variable cv;
    int activeReaders = 0;
    int activeWriters = 0;
    int waitingWriters = 0;
    int mode = 0; // 0 - приоритет читателей, 1 - приоритет писателей

    // Очередь запросов: 1 = читатель, 2 = писатель
    struct Request {
        int type;
        int id;
    };
    Request queue[100];
    int queueSize = 0;
}

void reader(int id, int readTime) {
    std::this_thread::sleep_for(std::chrono::milliseconds(rand() % 150));
    std::unique_lock<std::mutex> lock(rwMtx);
    
    // Добавляем читателя в очередь
    queue[queueSize++] = {1, id};
    std::cout << "[Читатель " << id << "] в очереди\n";

    // Ждем, пока наступит наша очередь и не будет писателя
    cv.wait(lock, [id] { 
        if (mode == 1 && waitingWriters > 0) return false;
        if (activeWriters > 0) return false;
        
        // Проверяем, мы ли первые в очереди
        for (int i = 0; i < queueSize; ++i) {
            if (queue[i].type == 1 && queue[i].id == id) return true;
            if (queue[i].type == 2) return false; // Если впереди писатель - ждем
        }
        return false;
    });

    // Удаляем себя из очереди
    for (int i = 0; i < queueSize; ++i) {
        if (queue[i].type == 1 && queue[i].id == id) {
            for (int j = i; j < queueSize - 1; ++j) queue[j] = queue[j + 1];
            queueSize--;
            break;
        }
    }
    
    activeReaders++;
    std::cout << "[Читатель " << id << "] начал читать (всего: " << activeReaders << ")\n";
    lock.unlock();
    
    std::this_thread::sleep_for(std::chrono::milliseconds(readTime));
    
    lock.lock();
    activeReaders--;
    std::cout << "[Читатель " << id << "] закончил читать (всего: " << activeReaders << ")\n";
    cv.notify_all();
}

void writer(int id, int writeTime) {
    std::this_thread::sleep_for(std::chrono::milliseconds(rand() % 150));
    std::unique_lock<std::mutex> lock(rwMtx);
    
    waitingWriters++;
    queue[queueSize++] = {2, id};
    std::cout << "[Писатель " << id << "] в очереди\n";

    // Ждем, пока наступит наша очередь и не будет активных читателей/писателей
    cv.wait(lock, [id] {
        if (activeReaders > 0 || activeWriters > 0) return false;
        
        // Проверяем, мы ли первые в очереди
        for (int i = 0; i < queueSize; ++i) {
            if (queue[i].type == 2 && queue[i].id == id) return true;
            // Если впереди другой писатель, или если впереди читатель (при приоритете читателей)
            if (mode == 0 && queue[i].type == 1) return false;
        }
        return false;
    });

    // Удаляем себя из очереди
    for (int i = 0; i < queueSize; ++i) {
        if (queue[i].type == 2 && queue[i].id == id) {
            for (int j = i; j < queueSize - 1; ++j) queue[j] = queue[j + 1];
            queueSize--;
            break;
        }
    }
    
    activeWriters++;
    waitingWriters--;
    std::cout << "[Писатель " << id << "] начал писать\n";
    lock.unlock();
    
    std::this_thread::sleep_for(std::chrono::milliseconds(writeTime));
    
    lock.lock();
    activeWriters--;
    std::cout << "[Писатель " << id << "] закончил писать\n";
    cv.notify_all();
}

void ReadersWriters::run() {
    std::cout << "\n--- Задача читателей-писателей ---\n";
    std::cout << "1. Приоритет читателей\n";
    std::cout << "2. Приоритет писателей\n";
    std::cout << "Выберите режим: ";
    std::cin >> mode;
    if (mode != 1) mode = 0;

    srand(static_cast<unsigned>(time(nullptr)));

    const int numReaders = 5;
    const int numWriters = 5;
    
    // Массив потоков без использования vector
    std::thread* threads = new std::thread[numReaders + numWriters];

    // Запускаем писателей
    for (int i = 0; i < numWriters; ++i) {
        threads[numReaders + i] = std::thread(writer, i + 1, 100 + rand() % 200);
    }

    // Запускаем читателей
    for (int i = 0; i < numReaders; ++i) {
        threads[i] = std::thread(reader, i + 1, 100 + rand() % 200);
    }

    // Ждем завершения всех
    for (int i = 0; i < numReaders + numWriters; ++i) {
        threads[i].join();
    }
    
    delete[] threads;
    std::cout << "--- Задача завершена ---\n\n";
}