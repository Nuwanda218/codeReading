/*******************************************************************************
* FileName:         LinkStack.cpp
* Author:           Your_Name
* Student Number:   3022244xxx
* Date:             2022/03/16 11:24:55
* Version:          v1.0
* Description:      Data Structure Experiment #3
*******************************************************************************/


#include "LinkStack.h"
#include <stdexcept>

//构造函数初始化链栈
LinkStack::LinkStack() : head(nullptr), length(0) {}

//析构函数释放链栈占用的内存
LinkStack::~LinkStack() {
    while (head != nullptr) {
        StackNode* temp = head;
        head = head->next;
        delete temp;
    }
}

//入栈操作
void LinkStack::push_back(int data){
    StackNode* newNode = new StackNode{nullptr, data};
    newNode->next = head;
    head = newNode;
    ++length;
}

// 获取栈顶元素
int LinkStack::top() const {
    if (head == nullptr) {
        return 0;  // 如果栈为空，返回0
    }
    return head->value;
}

// 出栈操作
void LinkStack::pop() {
    if (head == nullptr) {
        return;  // 如果栈为空，不执行任何操作
    }
    StackNode* temp = head;
    head = head->next;
    delete temp;
}
