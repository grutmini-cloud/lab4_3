#pragma once

#include <stdexcept>
#include "cardinal.h"
#include "ArraySequence.h"
#include "IGenerator.h"

template<class T>
class LazySequence {
private:
    IGenerator<T>* generator;
    ArraySequence<T> cache;

    void MaterializeUntil(int index) {
        while (cache.GetLength() <= index) {
            if (!generator->HasNext()) {
                throw std::out_of_range("Index out of range");
            }

            cache.Append(generator->GetNext());
        }
    }

public:
    explicit LazySequence(IGenerator<T>* gen)
        : generator(gen) {}

    ~LazySequence() {
        delete generator;
    }

    T Get(int index) {
        if (index < 0) {
            throw std::out_of_range("Negative index");
        }

        MaterializeUntil(index);

        return cache.Get(index);
    }

    T GetFirst() {
        return Get(0);
    }

    T GetLast() {
        Materialize();

        if (cache.GetLength() == 0) {
            throw std::out_of_range("Empty sequence");
        }

        return cache.GetLast();
    }

    Cardinal GetLength() {
        if (generator->IsInfinite()) {
            return Cardinal::Infinity();
        }

        while (generator->HasNext()) {
            cache.Append(generator->GetNext());
        }

        return Cardinal(cache.GetLength());
    }

    int GetMaterializedCount() const {
        return cache.GetLength();
    }

    ArraySequence<T> Materialize() {
        while (generator->HasNext()) {
            cache.Append(generator->GetNext());
        }

        return cache;
    }

    void Append(const T& item) {
        Materialize();
        cache.Append(item);
    }

    void Prepend(const T& item) {
        Materialize();
        cache.Prepend(item);
    }

    void InsertAt(const T& item, int index) {
        Materialize();
        cache.InsertAt(item, index);
    }

    ArraySequence<T> GetSubsequence(int start, int end) {
        MaterializeUntil(end);
        return cache.GetSubsequence(start, end);
    }

    ArraySequence<T> Concat(LazySequence<T>& other) {
        ArraySequence<T> result = Materialize();
        ArraySequence<T> second = other.Materialize();

        return result.Concat(second);
    }

    template<class TResult>
    ArraySequence<TResult> Map(TResult (*func)(T)) {
        ArraySequence<TResult> result;

        int index = 0;

        while (true) {
            try {
                result.Append(func(Get(index)));
                index++;
            }
            catch (...) {
                break;
            }
        }

        return result;
    }

    ArraySequence<T> Where(bool (*predicate)(T)) {
        ArraySequence<T> result;

        int index = 0;

        while (true) {
            try {
                T value = Get(index);

                if (predicate(value)) {
                    result.Append(value);
                }

                index++;
            }
            catch (...) {
                break;
            }
        }

        return result;
    }

    template<class TResult>
    TResult Reduce(TResult (*func)(TResult, T), TResult initialValue) {
        TResult result = initialValue;

        int index = 0;

        while (true) {
            try {
                result = func(result, Get(index));
                index++;
            }
            catch (...) {
                break;
            }
        }

        return result;
    }
};