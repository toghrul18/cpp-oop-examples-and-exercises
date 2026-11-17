#pragma once

#include <iostream>

using namespace std;


struct Node {
    int data;
    Node *next;
};
 class LinkedList {
    private:
    
    Node *head;

    public:

    //Constructor

    LinkedList () {
        
        head = nullptr;
    }

    LinkedList& insert(int value) {
    Node* newNode = new Node;
    newNode->data = value;
    newNode->next = head;
    head = newNode;

    return *this;
}

    LinkedList& display() {
    Node* current = head;

    while (current != nullptr) {
        cout << current->data << " ";
        current = current->next;
    }

    cout << endl;
    return *this;
}

    bool search(int value) {
    Node* current = head;

    while (current != nullptr) {
        if (current->data == value) {
            return true;
        }

        current = current->next;
    }

    return false;
}

LinkedList& remove(int value) {
    if (head == nullptr) {
        return *this;
    }

    if (head->data == value) {
        Node* temp = head;
        head = head->next;
        delete temp;
        return *this;
    }

    Node* previous = head;
    Node* current = head->next;

    while (current != nullptr) {
        if (current->data == value) {
            previous->next = current->next;
            delete current;
            return *this;
        }

        previous = current;
        current = current->next;
    }

    return *this;
}
LinkedList& append(int value) {
    Node* newNode = new Node;
    newNode->data = value;
    newNode->next = nullptr;

    if (head == nullptr) {
        head = newNode;
        return *this;
    }

    Node* current = head;

    while (current->next != nullptr) {
        current = current->next;
    }

    current->next = newNode;

    return *this;
}

~LinkedList() {
    Node* current = head;

    while (current != nullptr) {
        Node* nextNode = current->next;
        delete current;
        current = nextNode;
    }
}
Node* getHead() {
    return head;
}


        

 };