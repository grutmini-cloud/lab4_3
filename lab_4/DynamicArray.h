#pragma once

#include <stdexcept>

template<class T>
class DynamicArray {
private:
    T* data;
    int size;
    int capacity;

    void resize(int newCapacity) {
        T* newData = new T[newCapacity];

        for (int i = 0; i < size; i++) {
            newData[i] = data[i];
        }

        delete[] data;
        data = newData;
        capacity = newCapacity;
    }

public:
    DynamicArray()
        : size(0), capacity(4) {
        data = new T[capacity];
    }

    DynamicArray(int count)
        : size(count), capacity(count > 0 ? count : 4) {
        data = new T[capacity];
    }

    DynamicArray(const DynamicArray<T>& other)
        : size(other.size), capacity(other.capacity) {

        data = new T[capacity];

        for (int i = 0; i < size; i++) {
            data[i] = other.data[i];
        }
    }

    DynamicArray<T>& operator=(const DynamicArray<T>& other) {
        if (this == &other)
            return *this;

        delete[] data;

        size = other.size;
        capacity = other.capacity;

        data = new T[capacity];

        for (int i = 0; i < size; i++) {
            data[i] = other.data[i];
        }

        return *this;
    }

    ~DynamicArray() {
        delete[] data;
    }

    int GetSize() const {
        return size;
    }

    T Get(int index) const {
        if (index < 0 || index >= size)
            throw std::out_of_range("Index out of range");

        return data[index];
    }

    void Set(int index, const T& value) {
        if (index < 0 || index >= size)
            throw std::out_of_range("Index out of range");

        data[index] = value;
    }

    void PushBack(const T& value) {
        if (size == capacity)
            resize(capacity * 2);

        data[size++] = value;
    }

    void PushFront(const T& value) {
        if (size == capacity)
            resize(capacity * 2);

        for (int i = size; i > 0; i--) {
            data[i] = data[i - 1];
        }

        data[0] = value;
        size++;
    }

    void InsertAt(const T& value, int index) {
        if (index < 0 || index > size)
            throw std::out_of_range("Index out of range");

        if (size == capacity)
            resize(capacity * 2);

        for (int i = size; i > index; i--) {
            data[i] = data[i - 1];
        }

        data[index] = value;
        size++;
    }

    void RemoveAt(int index) {
        if (index < 0 || index >= size)
            throw std::out_of_range("Index out of range");

        for (int i = index; i < size - 1; i++) {
            data[i] = data[i + 1];
        }

        size--;
    }
};