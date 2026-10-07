#pragma once
template<class T>
class Node {
public:
    T data;        
    Node* next;    
    Node(T val) {
        data = val;      
        next = nullptr; 
    }
};

template<class T>
class Stack {
private:
    Node<T>* topPtr;

public:
    Stack();
    ~Stack();

    bool isEmpty();
    void push(T value);
    bool pop();
    T* peek();
};

template<class T>
Stack<T>::Stack() {
    topPtr = nullptr; 
}

template<class T>
Stack<T>::~Stack() {
    while (topPtr != nullptr) {
        Node<T>* temp = topPtr;
        topPtr = topPtr->next;
        delete temp;
    }
}

template<class T>
bool Stack<T>::isEmpty() {
    return (topPtr == nullptr);
}

template<class T>
void Stack<T>::push(T value) {
    Node<T>* newNode = new Node<T>(value);
    newNode->next = topPtr;
    topPtr = newNode;
}

template<class T>
bool Stack<T>::pop() {
    if (topPtr == nullptr) {
        return false;  
    }

    Node<T>* temp = topPtr;
    topPtr = topPtr->next;
    delete temp;

    return true;
}

template<class T>
T* Stack<T>::peek() {
    if (topPtr == nullptr) {
        return nullptr; 
    }
    return &(topPtr->data);
}
