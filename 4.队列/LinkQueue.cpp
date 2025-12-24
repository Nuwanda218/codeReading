#include "LinkQueue.h"
#include <iostream>
using namespace std;

// 定义节点结构（私有内部结构）
struct Node {
    int data;
    Node* next;
    Node(int val) : data(val), next(nullptr) {}
};

LinkQueue::LinkQueue() {
    frontPtr = nullptr;
    rearPtr = nullptr;
}

LinkQueue::~LinkQueue() {
    while (frontPtr) {
        Node* temp = frontPtr;
        frontPtr = frontPtr->next;
        delete temp;
    }
    rearPtr = nullptr;
}

void LinkQueue::push_back(int value) {
    Node* node = new Node(value);
    if (!rearPtr) {
        // 空队列
        frontPtr = rearPtr = node;
    } else {
        rearPtr->next = node;
        rearPtr = node;
    }
}

void LinkQueue::pop_front() {
    if (!frontPtr) {
        cout << "链式队列为空，无法出队" << endl;
        return;
    }
    Node* temp = frontPtr;
    frontPtr = frontPtr->next;
    if (!frontPtr) rearPtr = nullptr;
    delete temp;
}

int LinkQueue::front() const {
    if (!frontPtr) {
        cout << "链式队列为空" << endl;
        return 0;
    }
    return frontPtr->data;
}