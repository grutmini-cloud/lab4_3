#pragma once

#include "DynamicArray.h"

template<class T>
class ArraySequence {
private:
    DynamicArray<T> data;

public:
    ArraySequence() = default;

    ArraySequence(T* items, int count) {
        for (int i = 0; i < count; i++) {
            data.PushBack(items[i]);
        }
    }

    ArraySequence(const ArraySequence<T>& other)
        : data(other.data) {}

    int GetLength() const {
        return data.GetSize();
    }

    T Get(int index) const {
        return data.Get(index);
    }

    T GetFirst() const {
        if (GetLength() == 0)
            throw std::out_of_range("Sequence is empty");

        return data.Get(0);
    }

    T GetLast() const {
        if (GetLength() == 0)
            throw std::out_of_range("Sequence is empty");

        return data.Get(GetLength() - 1);
    }

    void Set(int index, const T& value) {
        data.Set(index, value);
    }

    void Append(const T& item) {
        data.PushBack(item);
    }

    void Prepend(const T& item) {
        data.PushFront(item);
    }

    void InsertAt(const T& item, int index) {
        data.InsertAt(item, index);
    }

    void RemoveAt(int index) {
        data.RemoveAt(index);
    }

    ArraySequence<T> GetSubsequence(int startIndex, int endIndex) const {
        if (startIndex < 0 ||
            endIndex >= GetLength() ||
            startIndex > endIndex)
            throw std::out_of_range("Invalid range");

        ArraySequence<T> result;

        for (int i = startIndex; i <= endIndex; i++) {
            result.Append(Get(i));
        }

        return result;
    }

    ArraySequence<T> Concat(const ArraySequence<T>& other) const {
        ArraySequence<T> result(*this);

        for (int i = 0; i < other.GetLength(); i++) {
            result.Append(other.Get(i));
        }

        return result;
    }
};