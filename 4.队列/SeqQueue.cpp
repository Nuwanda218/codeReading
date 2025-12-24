#include "SeqQueue.h"
#include <iostream>
using namespace std;

SeqQueue::SeqQueue() {
    capacity = 10;                 // 默认容量
    data = new int[capacity];      // 分配数组空间
    frontIndex = 0;                // 队首
    rearIndex = 0;                 // 队尾（指向下一个插入位置）
    count = 0;                     // 当前元素个数
}

// 析构函数
SeqQueue::~SeqQueue() {
    delete[] data;
}

// 入队操作：将元素插入队尾
void SeqQueue::push_back(int value) {
    if (count == capacity) {       // 队满
        cout << "顺序队列已满，无法插入 " << value << endl;
        return;
    }
    data[rearIndex] = value;       // 插入新元素
    rearIndex = (rearIndex + 1) % capacity; // 循环移动尾指针
    count++;
}

// 出队操作：删除队首元素
void SeqQueue::pop_front() {
    if (count == 0) {              // 队空
        cout << "顺序队列为空，无法出队" << endl;
        return;
    }
    frontIndex = (frontIndex + 1) % capacity; // 移动队首指针
    count--;
}

// 查看队首元素
int SeqQueue::front() const {
    if (count == 0) {              // 队空
        cout << "顺序队列为空" << endl;
        return 0;
    }
    return data[frontIndex];
}

