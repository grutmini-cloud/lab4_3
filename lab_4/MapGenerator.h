#pragma once

#include "IGenerator.h"

template<class T>
class MapGenerator : public IGenerator<T> {
private:
    IGenerator<T>* source;
    T (*func)(T);

public:
    MapGenerator(
        IGenerator<T>* generator,
        T (*mapFunction)(T))
        : source(generator),
          func(mapFunction) {}

    T GetNext() override {
        return func(source->GetNext());
    }

    bool HasNext() const override {
        return source->HasNext();
    }

    void Reset() override {
        source->Reset();
    }
};