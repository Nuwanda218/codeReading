/*******************************************************************************
* FileName:         LinkList.cpp
* Author:           Your_Name
* Student Number:   3022244xxx
* Date:             2023/02/26 11:24:55
* Version:          v1.0
* Description:      Data Structure Experiment #2
*                   作业在这个文件中完成，需要补全LinkList类的实现，
*                   写明必要的注释
*******************************************************************************/

#include "LinkList.h"
#include <iostream>

LinkList::LinkList(){
    head = nullptr; // 初始化头指针为空
    len = 0;        // 初始化链表长度为0
}

LinkList::~LinkList(){
    node* current = head;
    while (current != nullptr) {
        node* next = current->next; // 保存下一个节点
        delete current;             // 删除当前节点
        current = next;             // 移动到下一个节点
    }
    head = nullptr; // 将头指针置为空
}

int LinkList::length() const{
    return len; // 返回链表长度
}

int LinkList::getData(const int& location) const{
    if (location < 0 || location >= len) {
        throw std::out_of_range("Location is out of range."); // 如果位置不合法，抛出异常
    }
    node* current = head;
    for (int i = 0; i < location; ++i) {
        current = current->next; // 遍历到指定位置
    }
    return current->value; // 返回指定位置的值
}

void LinkList::insert(const int& data, const int& location){
    if (location < 0 || location > len) {
        throw std::out_of_range("Location is out of range."); // 如果位置不合法，抛出异常
    }
    node* newNode = new node{data, nullptr}; // 创建新节点
    if (location == 0) {
        newNode->next = head; // 如果插入位置为0，新节点指向原头节点
        head = newNode;       // 新节点成为新的头节点
    } else {
        node* current = head;
        for (int i = 0; i < location - 1; ++i) {
            current = current->next; // 遍历到插入位置的前一个节点
        }
        newNode->next = current->next; // 新节点指向下一个节点
        current->next = newNode;       // 前一个节点指向新节点
    }
    ++len; // 链表长度加1
}

bool LinkList::remove(const int& location){
    if (location < 0 || location >= len) {
        return false; // 如果位置不合法，返回false
    }
    node* toDelete;
    if (location == 0) {
        toDelete = head; // 如果删除位置为0，删除头节点
        head = head->next; // 头指针指向下一个节点
    } else {
        node* current = head;
        for (int i = 0; i < location - 1; ++i) {
            current = current->next; // 遍历到删除位置的前一个节点
        }
        toDelete = current->next; // 要删除的节点
        current->next = toDelete->next; // 前一个节点指向下一个节点
    }
    delete toDelete; // 删除节点
    --len; // 链表长度减1
    return true; // 返回true表示删除成功
}

void LinkList::converse(){
    if (len <= 1) {
        return; // 如果链表长度小于等于1，无需翻转
    }
    node* prev = nullptr; // 前一个节点
    node* current = head; // 当前节点
    node* next = nullptr; // 下一个节点
    while (current != nullptr) {
        next = current->next; // 保存下一个节点
        current->next = prev; // 当前节点指向前一个节点
        prev = current;       // 前一个节点后移
        current = next;       // 当前节点后移
    }
    head = prev; // 更新头指针
}

void LinkList::append(const LinkList& append_list) {
    if (append_list.head == nullptr) {
        return; // 如果要拼接的链表为空，直接返回
    }

    if (head == nullptr) {
        // 如果当前链表为空，直接复制要拼接的链表
        node* current = append_list.head;
        while (current != nullptr) {
            insert(current->value, len); // 插入新节点到当前链表
            current = current->next;
        }
        return;
    }

    // 遍历到当前链表的最后一个节点
    node* current = head;
    while (current->next != nullptr) {
        current = current->next;
    }

    // 遍历要拼接的链表，逐个节点复制
    node* appendCurrent = append_list.head;
    while (appendCurrent != nullptr) {
        node* newNode = new node{appendCurrent->value, nullptr}; // 创建新节点
        current->next = newNode; // 将新节点链接到当前链表
        current = newNode; // 移动到新节点
        appendCurrent = appendCurrent->next; // 移动到下一个要拼接的节点
    }

    len += append_list.len; // 更新长度
}