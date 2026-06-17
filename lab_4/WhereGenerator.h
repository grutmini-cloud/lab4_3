#pragma once

#include "IGenerator.h"

template<class T>
class WhereGenerator : public IGenerator<T> {
private:
    IGenerator<T>* source;
    bool (*predicate)(T);

public:
    WhereGenerator(IGenerator<T>* generator,bool (*condition)(T))
        : source(generator),
          predicate(condition) {}

    T GetNext() override {
        while (source->HasNext()) {

            T value = source->GetNext();

            if (predicate(value)) {
                return value;
            }
        }

        throw std::out_of_range("No more elements");
    }

    bool HasNext() const override {
        return source->HasNext();
    }

    void Reset() override {
        source->Reset();
    }
};