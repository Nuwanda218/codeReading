#include "CycLink.h"
#include <iostream>

CycList::CycList() {
    tail = nullptr; // 初始化尾指针为空
    len = 0;        // 初始化链表长度为0
}

CycList::~CycList() {
    if (tail == nullptr) {
        return; // 如果链表为空，直接返回
    }
    node* current = tail->next; // 从头节点开始
    while (current != tail) {
        node* next = current->next; // 保存下一个节点
        delete current;             // 删除当前节点
        current = next;             // 移动到下一个节点
    }
    delete tail; // 删除尾节点
    tail = nullptr; // 将尾指针置为空
}

int CycList::length() const {
    return len; // 返回链表长度
}

int CycList::getData(const int& location) const {
    if (location < 0 || location >= len) {
        throw std::out_of_range("Location is out of range."); // 如果位置不合法，抛出异常
    }
    node* current = tail->next; // 从头节点开始
    for (int i = 0; i < location; ++i) {
        current = current->next; // 遍历到指定位置
    }
    return current->value; // 返回指定位置的值
}

void CycList::insert(const int& data, const int& location) {
    if (location < 0 || location > len) {
        throw std::out_of_range("Location is out of range."); // 如果位置不合法，抛出异常
    }
    node* newNode = new node{data, nullptr}; // 创建新节点
    if (location == 0) {
        if (tail == nullptr) {
            tail = newNode; // 如果链表为空，新节点成为尾节点
            newNode->next = newNode; // 新节点的下一个节点指向自己
        } else {
            newNode->next = tail->next; // 新节点指向原头节点
            tail->next = newNode;       // 尾节点指向新节点
        }
    } else {
        node* current = tail->next;
        for (int i = 0; i < location - 1; ++i) {
            current = current->next; // 遍历到插入位置的前一个节点
        }
        newNode->next = current->next; // 新节点指向下一个节点
        current->next = newNode;       // 前一个节点指向新节点
        if (location == len) {
            tail = newNode; // 如果插入位置是尾部，更新尾节点
        }
    }
    ++len; // 链表长度加1
}

bool CycList::remove(const int& location) {
    if (location < 0 || location >= len) {
        return false; // 如果位置不合法，返回false
    }
    if (location == 0) {
        if (tail == nullptr) {
            return false; // 如果链表为空，返回false
        }
        node* toDelete = tail->next; // 要删除的节点
        if (tail == toDelete) {
            delete toDelete; // 如果链表只有一个节点，删除该节点
            tail = nullptr; // 将尾指针置为空
        } else {
            tail->next = toDelete->next; // 尾节点指向下一个节点
            delete toDelete;             // 删除头节点
        }
    } else {
        node* current = tail->next;
        for (int i = 0; i < location - 1; ++i) {
            current = current->next; // 遍历到删除位置的前一个节点
        }
        node* toDelete = current->next; // 要删除的节点
        current->next = toDelete->next; // 前一个节点指向下一个节点
        if (location == len - 1) {
            tail = current; // 如果删除位置是尾部，更新尾节点
        }
        delete toDelete; // 删除节点
    }
    --len; // 链表长度减1
    return true; // 返回true表示删除成功
}

void CycList::converse() {
    if (len <= 1) {
        return; // 如果链表长度小于等于1，无需翻转
    }

    node* current = tail->next; // 从头节点开始
    node* prev = nullptr;       // 前一个节点
    node* next = nullptr;       // 下一个节点

    while (current != tail) {
        next = current->next; // 保存下一个节点
        current->next = prev; // 当前节点指向前一个节点
        prev = current;       // 前一个节点后移
        current = next;       // 当前节点后移
    }

    // 最后一个节点（原尾节点）的 next 指向 prev（原头节点）
    tail->next = prev;

    // 更新新的头节点和尾节点
    node* newHead = tail; // 新的头节点是原尾节点
    tail = prev;          // 新的尾节点是原头节点
    tail->next = newHead; // 新的尾节点的 next 指向新的头节点，形成循环
}
