#pragma once

template<class T>
class OnlineStatistics {
private:
    T minValue;
    T maxValue;
    double sum;
    int count;

public:
    OnlineStatistics()
        : sum(0), count(0) {}

    void Add(const T& value) {
        if (count == 0) {
            minValue = value;
            maxValue = value;
        }
        else {
            if (value < minValue) {
                minValue = value;
            }

            if (value > maxValue) {
                maxValue = value;
            }
        }

        sum += value;
        count++;
    }

    T GetMin() const {
        return minValue;
    }

    T GetMax() const {
        return maxValue;
    }

    double GetSum() const {
        return sum;
    }

    double GetAverage() const {
        if (count == 0) {
            return 0;
        }

        return sum / count;
    }

    int GetCount() const {
        return count;
    }
};