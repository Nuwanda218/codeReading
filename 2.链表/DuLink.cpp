#include "DuLink.h"
#include <iostream>

DuList::DuList() {
    head = nullptr; // 初始化头指针为空
    tail = nullptr; // 初始化尾指针为空
    len = 0;        // 初始化链表长度为0
}

DuList::~DuList() {
    node* current = head;
    while (current != nullptr) {
        node* next = current->next; // 保存下一个节点
        delete current;             // 删除当前节点
        current = next;             // 移动到下一个节点
    }
    head = nullptr; // 将头指针置为空
    tail = nullptr; // 将尾指针置为空
}

int DuList::length() const {
    return len; // 返回链表长度
}

int DuList::getData(const int& location) const {
    if (location < 0 || location >= len) {
        throw std::out_of_range("Location is out of range."); // 如果位置不合法，抛出异常
    }
    node* current = head;
    for (int i = 0; i < location; ++i) {
        current = current->next; // 遍历到指定位置
    }
    return current->value; // 返回指定位置的值
}

void DuList::insert(const int& data, const int& location) {
    if (location < 0 || location > len) {
        throw std::out_of_range("Location is out of range."); // 如果位置不合法，抛出异常
    }
    node* newNode = new node{data, nullptr, nullptr}; // 创建新节点
    if (location == 0) {
        if (head == nullptr) {
            head = newNode; // 如果链表为空，新节点成为头节点和尾节点
            tail = newNode;
        } else {
            newNode->next = head; // 新节点指向原头节点
            head->prev = newNode; // 原头节点的前驱指针指向新节点
            head = newNode;       // 新节点成为新的头节点
        }
    } else {
        node* current = head;
        for (int i = 0; i < location - 1; ++i) {
            current = current->next; // 遍历到插入位置的前一个节点
        }
        newNode->next = current->next; // 新节点指向下一个节点
        newNode->prev = current;       // 新节点的前驱指针指向前一个节点
        if (current->next != nullptr) {
            current->next->prev = newNode; // 下一个节点的前驱指针指向新节点
        }
        current->next = newNode; // 前一个节点指向新节点
        if (location == len) {
            tail = newNode; // 如果插入位置是尾部，更新尾节点
        }
    }
    ++len; // 链表长度加1
}

bool DuList::remove(const int& location) {
    if (location < 0 || location >= len) {
        return false; // 如果位置不合法，返回false
    }
    node* toDelete;
    if (location == 0) {
        toDelete = head; // 如果删除位置为0，删除头节点
        head = head->next; // 头指针指向下一个节点
        if (head != nullptr) {
            head->prev = nullptr; // 更新新头节点的前驱指针
        } else {
            tail = nullptr; // 如果链表为空，尾指针也置为空
        }
    } else {
        node* current = head;
        for (int i = 0; i < location; ++i) {
            current = current->next; // 遍历到删除位置的节点
        }
        toDelete = current; // 要删除的节点
        if (current->prev != nullptr) {
            current->prev->next = current->next; // 前一个节点指向下一个节点
        }
        if (current->next != nullptr) {
            current->next->prev = current->prev; // 下一个节点的前驱指针指向前一个节点
        }
        if (location == len - 1) {
            tail = current->prev; // 如果删除位置是尾部，更新尾节点
        }
    }
    delete toDelete; // 删除节点
    --len; // 链表长度减1
    return true; // 返回true表示删除成功
}

void DuList::converse() {
    if (len <= 1) {
        return; // 如果链表长度小于等于1，无需翻转
    }
    node* current = head; // 当前节点
    node* temp = nullptr; // 临时节点
    while (current != nullptr) {
        temp = current->prev; // 保存当前节点的前驱
        current->prev = current->next; // 当前节点的前驱指向后继
        current->next = temp; // 当前节点的后继指向前驱
        current = current->prev; // 移动到下一个节点
    }
    if (temp != nullptr) {
        head = temp->prev; // 更新头指针
        tail = temp;       // 更新尾指针
    }
}
