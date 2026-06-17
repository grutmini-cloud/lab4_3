#pragma once

#include <stdexcept>

template<class T>
class LinkedList{
private:
    struct Node{
        T data;
        Node* next;

        Node(T value){
            data=value;
            next=nullptr;
        }
    };

    Node* head;
    Node* tail;
    int size;

public:
    LinkedList(){
        head=nullptr;
        tail=nullptr;
        size=0;
    }

    LinkedList(T* items,int count){
        head=nullptr;
        tail=nullptr;
        size=0;

        for(int i=0;i<count;i++)
            Append(items[i]);
    }

    LinkedList(const LinkedList<T>& other){
        head=nullptr;
        tail=nullptr;
        size=0;

        Node* current=other.head;

        while(current){
            Append(current->data);
            current=current->next;
        }
    }

    ~LinkedList(){
        Node* current=head;

        while(current){
            Node* temp=current;
            current=current->next;
            delete temp;
        }
    }

    T GetFirst() const{
        if(size==0)
            throw std::out_of_range("Empty list");

        return head->data;
    }

    T GetLast() const{
        if(size==0)
            throw std::out_of_range("Empty list");

        return tail->data;
    }

    T Get(int index) const{
        if(index<0||index>=size)
            throw std::out_of_range("Index out of range");

        Node* current=head;

        for(int i=0;i<index;i++)
            current=current->next;

        return current->data;
    }

    int GetLength() const{
        return size;
    }

    void Append(T item){
        Node* node=new Node(item);

        if(size==0){
            head=node;
            tail=node;
        }
        else{
            tail->next=node;
            tail=node;
        }

        size++;
    }

    void Prepend(T item){
        Node* node=new Node(item);

        node->next=head;
        head=node;

        if(size==0)
            tail=node;

        size++;
    }

    void InsertAt(T item,int index){
        if(index<0||index>size)
            throw std::out_of_range("Index out of range");

        if(index==0){
            Prepend(item);
            return;
        }

        if(index==size){
            Append(item);
            return;
        }

        Node* current=head;

        for(int i=0;i<index-1;i++)
            current=current->next;

        Node* node=new Node(item);

        node->next=current->next;
        current->next=node;

        size++;
    }
};