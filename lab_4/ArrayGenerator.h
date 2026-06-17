#pragma once

#include "IGenerator.h"
#include "ArraySequence.h"

template<class T>
class ArrayGenerator : public IGenerator<T> {
private:
    const ArraySequence<T>* sequence;
    int index;

public:
    explicit ArrayGenerator(const ArraySequence<T>& seq)
        : sequence(&seq), index(0) {}

    T GetNext() override {
        return sequence->Get(index++);
    }

    bool HasNext() const override {
        return index < sequence->GetLength();
    }

    void Reset() override {
        index = 0;
    }

    bool IsInfinite() const override {
        return false;
    }
};