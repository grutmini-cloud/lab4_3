#pragma once

#include "ArraySequence.h"

template<class T>
class WriteOnlyStream {
private:
    ArraySequence<T> data;
    int position;

public:
    WriteOnlyStream()
        : position(0) {}

    int Write(const T& value) {
        data.Append(value);
        position++;

        return position;
    }

    int GetPosition() const {
        return position;
    }

    ArraySequence<T>& GetData() {
        return data;
    }
};