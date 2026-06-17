#pragma once

template<class T>
class Sequence{
public:
    virtual T GetFirst() const = 0;
    virtual T GetLast() const = 0;
    virtual T Get(int index) const = 0;

    virtual int GetLength() const = 0;

    virtual Sequence<T>* Append(T item) = 0;
    virtual Sequence<T>* Prepend(T item) = 0;
    virtual Sequence<T>* InsertAt(T item,int index) = 0;

    virtual Sequence<T>* GetSubsequence(int start,int end) const = 0;

    virtual Sequence<T>* Concat(Sequence<T>* other) const = 0;

    virtual Sequence<T>* Where(bool (*predicate)(T)) const = 0;

    virtual Sequence<T>* Map(T (*func)(T)) const = 0;

    virtual T Reduce(T (*func)(T,T),T startValue) const = 0;

    virtual ~Sequence() = default;
};