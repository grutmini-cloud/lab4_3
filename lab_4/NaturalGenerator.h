#pragma once

#include "IGenerator.h"

template<class T>
class NaturalGenerator : public IGenerator<T> {
private:
    T current;

public:
    explicit NaturalGenerator(T start = 0)
        : current(start) {}

    T GetNext() override {
        return current++;
    }

    bool HasNext() const override {
        return true;
    }

    void Reset() override {
        current = 0;
    }

    bool IsInfinite() const override {
        return true;
    }
};