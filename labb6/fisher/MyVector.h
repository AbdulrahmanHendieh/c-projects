// LiuID: Abdhe895
// Name: Abdulrahman Hendieh
#ifndef MY_VECTOR_H
#define MY_VECTOR_H

#include "MyException.h"

template <typename T>
class MyVector
{

public:
    MyVector();

    ~MyVector();

    MyVector(const MyVector& other);

    MyVector& operator =(const MyVector& other);


    void push_back(const T&);

    void pop_back();

    T& operator[](unsigned i);

    const T& operator[](unsigned i)const;

    bool empty()const;

    T* begin();

    T* end();

    void clear();

    unsigned size()const;




private:
    T* storage;
    unsigned capacity;
    unsigned numberOfElements;

    //Helper Functions

    void copy_data(const MyVector& other);
    void checkBounds(unsigned i) const;
};





template<typename T>
MyVector<T>::MyVector(){
    capacity = 1;
    numberOfElements = 0;
    storage = new T[capacity];
}


template<typename T>
MyVector<T>::~MyVector(){
    delete[] storage;
}

template<typename T>
MyVector<T>::MyVector(const MyVector& other){
    copy_data(other);

}

template<typename T>
MyVector<T>& MyVector<T>::operator =(const MyVector& other){

    if (this != &other){
        delete[] storage;
        copy_data(other);
    }
    return *this;
}

template<typename T>
void MyVector<T>::push_back(const T& e){

    if (numberOfElements == capacity){
        unsigned new_capacity = capacity * 2;
        T* new_storge = new T[new_capacity];

        for (unsigned i = 0; i < numberOfElements; i++){
            new_storge[i] = storage[i];
        }

        delete[] storage;
        storage = new_storge;
        capacity = new_capacity;

    }
    storage[numberOfElements] = e;
    numberOfElements++;
}

template<typename T>
void MyVector<T>::pop_back(){

    if (numberOfElements != 0){
        numberOfElements = numberOfElements - 1;
    }

}

template<typename T>
T& MyVector<T>::operator[](unsigned i){

    checkBounds(i);
    return storage[i];

}

template<typename T>
const T& MyVector<T>::operator[](unsigned i)const{
    checkBounds(i);
    return storage[i];
}

template<typename T>
bool MyVector<T>::empty()const{
    return numberOfElements == 0;
}

template<typename T>
void MyVector<T>::clear(){
    delete[] storage;
    capacity = 1;
    numberOfElements = 0;
    storage = new T[capacity];
}

template<typename T>
unsigned MyVector<T>::size()const{

    return numberOfElements;
}

template<typename T>
T* MyVector<T>::begin(){
    return storage;

}

template<typename T>
T* MyVector<T>::end(){
    return storage + numberOfElements;
}

// Helper Functions
template<typename T>
void MyVector<T>::copy_data(const MyVector& other){
    capacity = other.capacity;
    numberOfElements = other.numberOfElements;
    storage = new T[capacity];

    for (unsigned i = 0; i < numberOfElements; i++){
        storage[i] = other.storage[i];
    }
}

template<typename T>
void MyVector<T>::checkBounds(unsigned i) const{
    if (i >= numberOfElements){
        MYEXCEPTION("Index out of bounds");
    }
}






#endif // MY_VECTOR_H
