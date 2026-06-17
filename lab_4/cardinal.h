#pragma once

#include <iostream>

class Cardinal {
private:
    bool infinite;
    size_t value;

public:
    Cardinal()
        : infinite(false), value(0) {}

    Cardinal(size_t val)
        : infinite(false), value(val) {}

    static Cardinal Infinity() {
        Cardinal result;
        result.infinite = true;
        return result;
    }

    bool IsInfinite() const {
        return infinite;
    }

    size_t GetValue() const {
        return value;
    }

    friend std::ostream& operator<<(std::ostream& os, const Cardinal& c) {
        if (c.infinite) {
            os << "Infinity";
        }
        else {
            os << c.value;
        }

        return os;
    }
};