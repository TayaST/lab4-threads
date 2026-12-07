#include "Domain.h"

// ==================== Product ====================
char* Product::copyString(const char* src) {
    if (!src) return nullptr;
    int len = 0;
    while (src[len]) ++len;
    char* dst = new char[len + 1];
    for (int i = 0; i <= len; ++i) dst[i] = src[i];
    return dst;
}

Product::Product() : name(nullptr) {}
Product::Product(const char* n) : name(copyString(n)) {}
Product::Product(const Product& other) : name(copyString(other.name)) {}
Product& Product::operator=(const Product& other) {
    if (this != &other) {
        delete[] name;
        name = copyString(other.name);
    }
    return *this;
}
Product::~Product() { delete[] name; }
const char* Product::getName() const { return name; }
bool Product::equals(const char* other) const {
    if (!name || !other) return false;
    int i = 0;
    while (name[i] && other[i]) {
        if (name[i] != other[i]) return false;
        ++i;
    }
    return name[i] == '\0' && other[i] == '\0';
}

// ==================== Dish ====================
char* Dish::copyString(const char* src) {
    if (!src) return nullptr;
    int len = 0;
    while (src[len]) ++len;
    char* dst = new char[len + 1];
    for (int i = 0; i <= len; ++i) dst[i] = src[i];
    return dst;
}

Dish::Dish() : name(nullptr), products(nullptr), productCount(0) {}

Dish::Dish(const char* n, const char** productNames, int count)
    : name(copyString(n)), productCount(count) {
    products = new Product[count];
    for (int i = 0; i < count; ++i) {
        products[i] = Product(productNames[i]);
    }
}

Dish::Dish(const Dish& other)
    : name(copyString(other.name)), productCount(other.productCount) {
    products = new Product[other.productCount];
    for (int i = 0; i < productCount; ++i) {
        products[i] = other.products[i];
    }
}

Dish& Dish::operator=(const Dish& other) {
    if (this != &other) {
        delete[] name;
        delete[] products;
        name = copyString(other.name);
        productCount = other.productCount;
        products = new Product[productCount];
        for (int i = 0; i < productCount; ++i) {
            products[i] = other.products[i];
        }
    }
    return *this;
}

Dish::~Dish() {
    delete[] name;
    delete[] products;
}

const char* Dish::getName() const { return name; }
int Dish::getProductCount() const { return productCount; }
const Product& Dish::getProduct(int index) const { return products[index]; }
bool Dish::containsProduct(const char* productName) const {
    for (int i = 0; i < productCount; ++i) {
        if (products[i].equals(productName)) return true;
    }
    return false;
}

// ==================== DishArray ====================
DishArray::DishArray() : data(nullptr), size(0), capacity(0) {}
DishArray::DishArray(const DishArray& other)
    : data(nullptr), size(other.size), capacity(other.capacity) {
    data = new Dish[capacity];
    for (int i = 0; i < size; ++i) data[i] = other.data[i];
}
DishArray& DishArray::operator=(const DishArray& other) {
    if (this != &other) {
        delete[] data;
        size = other.size;
        capacity = other.capacity;
        data = new Dish[capacity];
        for (int i = 0; i < size; ++i) data[i] = other.data[i];
    }
    return *this;
}
DishArray::~DishArray() { delete[] data; }
void DishArray::resize(int newCapacity) {
    Dish* newData = new Dish[newCapacity];
    for (int i = 0; i < size; ++i) newData[i] = data[i];
    delete[] data;
    data = newData;
    capacity = newCapacity;
}
void DishArray::add(const Dish& dish) {
    if (size >= capacity) resize(capacity == 0 ? 4 : capacity * 2);
    data[size++] = dish;
}
int DishArray::getSize() const { return size; }
const Dish& DishArray::get(int index) const { return data[index]; }
Dish& DishArray::get(int index) { return data[index]; }

// ==================== IntArray ====================
IntArray::IntArray() : data(nullptr), size(0), capacity(0) {}
IntArray::IntArray(const IntArray& other)
    : data(nullptr), size(other.size), capacity(other.capacity) {
    data = new int[capacity];
    for (int i = 0; i < size; ++i) data[i] = other.data[i];
}
IntArray& IntArray::operator=(const IntArray& other) {
    if (this != &other) {
        delete[] data;
        size = other.size;
        capacity = other.capacity;
        data = new int[capacity];
        for (int i = 0; i < size; ++i) data[i] = other.data[i];
    }
    return *this;
}
IntArray::~IntArray() { delete[] data; }
void IntArray::resize(int newCapacity) {
    int* newData = new int[newCapacity];
    for (int i = 0; i < size; ++i) newData[i] = data[i];
    delete[] data;
    data = newData;
    capacity = newCapacity;
}
void IntArray::add(int val) {
    if (size >= capacity) resize(capacity == 0 ? 4 : capacity * 2);
    data[size++] = val;
}
int IntArray::getSize() const { return size; }
int IntArray::get(int index) const { return data[index]; }