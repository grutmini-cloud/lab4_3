#pragma once

#include "IGenerator.h"

template<class T>
class ConcatGenerator : public IGenerator<T> {
private:
    IGenerator<T>* first;
    IGenerator<T>* second;

public:
    ConcatGenerator(
        IGenerator<T>* firstGenerator,
        IGenerator<T>* secondGenerator)
        : first(firstGenerator),
          second(secondGenerator) {}

    T GetNext() override {

        if (first->HasNext()) {
            return first->GetNext();
        }

        return second->GetNext();
    }

    bool HasNext() const override {
        return first->HasNext() || second->HasNext();
    }

    void Reset() override {
        first->Reset();
        second->Reset();
    }
};