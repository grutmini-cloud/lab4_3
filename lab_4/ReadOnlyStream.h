#pragma once

#include <stdexcept>

#include "LazySequence.h"

template<class T>
class ReadOnlyStream {
private:
    LazySequence<T>* sequence;
    int position;

public:
    explicit ReadOnlyStream(LazySequence<T>* seq)
        : sequence(seq), position(0) {}

    bool IsEndOfStream() {
        try {
            sequence->Get(position);
            return false;
        }
        catch (...) {
            return true;
        }
    }

    T Read() {
        if (IsEndOfStream()) {
            throw std::out_of_range("End of stream");
        }

        return sequence->Get(position++);
    }

    int GetPosition() const {
        return position;
    }

    void Reset() {
        position = 0;
    }
};