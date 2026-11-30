
#ifndef MY_PRIORITY_QUEUE_H
#define MY_PRIORITY_QUEUE_H

#include "MyVector.h"
#include "MyException.h"

#include <utility>
template <typename T, typename C>
class MyPriorityQueue
{
    MyVector<T> vector_array;
    C strictly_larger_operator;

public:
    // Creates an empty priority queue.
    MyPriorityQueue();

    // Destroys the priority queue.
    ~MyPriorityQueue();

    // Adds an element while maintaining heap order.
    void push(const T& t);

    // Returns the element with the highest priority.
    T top()const;

    // Removes the element with the highest priority.
    void pop();

    // Checks if the priority queue is empty.
    bool empty()const;

    // Returns the number of elements in the priority queue.
    unsigned size() const;

private:

};

template <typename T, typename C>
MyPriorityQueue<T,C>::MyPriorityQueue(){}

template <typename T, typename C>
MyPriorityQueue<T,C>::~MyPriorityQueue(){}

template <typename T, typename C>
void MyPriorityQueue<T,C>::push(const T& t){

    vector_array.push_back(t);
    unsigned current_possition = vector_array.size() - 1;

    while (current_possition > 0 ){
        unsigned parent = (current_possition - 1) / 2;

        if (strictly_larger_operator(vector_array[parent], vector_array[current_possition])){
            std::swap(vector_array[parent], vector_array[current_possition]);
            current_possition = parent;
        } else{
            break;
        }
    }

}


template <typename T, typename C>
void MyPriorityQueue<T,C>::pop(){

    if (vector_array.empty()){
        MYEXCEPTION("Priority queue is empty");
    }
    vector_array[0] = vector_array[vector_array.size() - 1];
    vector_array.pop_back();

    unsigned current_pos = 0;
    unsigned left_child = 2 * current_pos + 1;

    while (left_child < vector_array.size()){
        unsigned best_child = left_child;
        unsigned right_child = 2 * current_pos + 2;

        if (right_child < vector_array.size()
            && strictly_larger_operator(vector_array[left_child], vector_array [right_child])){
            best_child = right_child;
        }

        if (strictly_larger_operator(vector_array[current_pos], vector_array[best_child])){
            std::swap(vector_array[current_pos], vector_array[best_child]);
            current_pos = best_child;
            left_child = 2 * current_pos + 1;
        }else{
            break;
        }



    }

}



template <typename T, typename C>
T MyPriorityQueue<T,C>::top()const{
    if (vector_array.empty()){
        MYEXCEPTION("Priority queue is empty");
    }
    return vector_array[0];
}



template <typename T, typename C>
bool MyPriorityQueue<T,C>::empty()const{
   return vector_array.empty();
}

template <typename T, typename C>
unsigned MyPriorityQueue<T,C>::size()const{
    return vector_array.size();
}

#endif // MY_PRIORITY_QUEUE_H
