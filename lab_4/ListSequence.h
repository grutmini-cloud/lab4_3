#pragma once

#include "Sequence.h"
#include "LinkedList.h"

template<class T>
class ListSequence:public Sequence<T>{
private:
    LinkedList<T>* data;

public:
    ListSequence(){
        data=new LinkedList<T>();
    }

    ListSequence(T* items,int count){
        data=new LinkedList<T>(items,count);
    }

    ListSequence(const ListSequence<T>& other){
        data=new LinkedList<T>(*other.data);
    }

    ~ListSequence(){
        delete data;
    }

    T GetFirst() const override{
        return data->GetFirst();
    }

    T GetLast() const override{
        return data->GetLast();
    }

    T Get(int index) const override{
        return data->Get(index);
    }

    int GetLength() const override{
        return data->GetLength();
    }

    Sequence<T>* Append(T item) override{
        data->Append(item);
        return this;
    }

    Sequence<T>* Prepend(T item) override{
        data->Prepend(item);
        return this;
    }

    Sequence<T>* InsertAt(T item,int index) override{
        data->InsertAt(item,index);
        return this;
    }

    Sequence<T>* GetSubsequence(int start,int end) const override{
        if(start<0||end>=data->GetLength()||start>end)
            throw std::out_of_range("Index out of range");

        ListSequence<T>* result=new ListSequence<T>();

        for(int i=start;i<=end;i++)
            result->Append(data->Get(i));

        return result;
    }

    Sequence<T>* Concat(Sequence<T>* other) const override{
        ListSequence<T>* result=new ListSequence<T>();

        for(int i=0;i<data->GetLength();i++)
            result->Append(data->Get(i));

        for(int i=0;i<other->GetLength();i++)
            result->Append(other->Get(i));

        return result;
    }

    Sequence<T>* Map(T (*func)(T)) const override{
        ListSequence<T>* result=new ListSequence<T>();

        for(int i=0;i<data->GetLength();i++)
            result->Append(func(data->Get(i)));

        return result;
    }

    Sequence<T>* Where(bool (*predicate)(T)) const override{
        ListSequence<T>* result=new ListSequence<T>();

        for(int i=0;i<data->GetLength();i++){
            T value=data->Get(i);

            if(predicate(value))
                result->Append(value);
        }

        return result;
    }
};