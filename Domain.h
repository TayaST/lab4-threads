#ifndef DOMAIN_H
#define DOMAIN_H

// ==================== Product ====================
class Product {
private:
    char* name;
    static char* copyString(const char* src);
public:
    Product();
    Product(const char* n);
    Product(const Product& other);
    Product& operator=(const Product& other);
    ~Product();

    const char* getName() const;
    bool equals(const char* other) const;
};

// ==================== Dish ====================
class Dish {
private:
    char* name;
    Product* products;
    int productCount;
    static char* copyString(const char* src);
public:
    Dish();
    Dish(const char* n, const char** productNames, int count);
    Dish(const Dish& other);
    Dish& operator=(const Dish& other);
    ~Dish();

    const char* getName() const;
    int getProductCount() const;
    const Product& getProduct(int index) const;
    bool containsProduct(const char* productName) const;
};

// ==================== DishArray ====================
class DishArray {
private:
    Dish* data;
    int size;
    int capacity;
    void resize(int newCapacity);
public:
    DishArray();
    DishArray(const DishArray& other);
    DishArray& operator=(const DishArray& other);
    ~DishArray();

    void add(const Dish& dish);
    int getSize() const;
    const Dish& get(int index) const;
    Dish& get(int index);
};

// ==================== IntArray ====================
class IntArray {
private:
    int* data;
    int size;
    int capacity;
    void resize(int newCapacity);
public:
    IntArray();
    IntArray(const IntArray& other);
    IntArray& operator=(const IntArray& other);
    ~IntArray();
    void add(int val);
    int getSize() const;
    int get(int index) const;
};

#endif