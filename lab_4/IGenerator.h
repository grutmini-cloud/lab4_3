#pragma once

template<class T>
class IGenerator {
public:
    virtual T GetNext() = 0;

    virtual bool HasNext() const = 0;

    virtual void Reset() = 0;

    virtual bool IsInfinite() const = 0;

    virtual ~IGenerator() = default;
};