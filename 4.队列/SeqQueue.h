/*******************************************************************************
* FileName:         SeqStack.h
* Author:           your_name
* Student Number:   3022244xxx
* Date:             2023/03/17 11:24:55
* Version:          v1.0
* Description:      Data Structure Experiment #4
*                   待完成的SeqQueue.h文件
*******************************************************************************/

#ifndef SEQQUEUE_H
#define SEQQUEUE_H

#include "MyQueue.h"

class SeqQueue: public MyQueue{
private:
    int* data;       // 存储元素的数组
    int frontIndex;  // 队首索引
    int rearIndex;   // 队尾索引（指向下一个插入位置）
    int capacity;    // 队列最大容量
    int count;       // 当前元素个数
public:
    SeqQueue();
    virtual ~SeqQueue();
    void pop_front();
    void push_back(int data);
    int front() const;
};
#endif