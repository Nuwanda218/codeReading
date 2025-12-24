/*******************************************************************************
* FileName:         SeqList.cpp
* Author:           XXX
* Student Number:   3022218126
* Date:             2023/02/23 11:24:55
* Version:          v1.0
* Description:      Data Structure Experiment #1
*                   作业在这个文件中完成，需要补全SeqList类的实现，
*                   给出了构造函数与析构函数的例子.
*                   写明必要的注释
*******************************************************************************/

#include "SeqList.h"
#include <stdexcept> // 用于抛出异常

/*
    使用初始化列表来初始化const变量LIST_SIZE，
    并动态分配LIST_SIZE长度的数组。
*/
SeqList::SeqList(const int& listSize) :LIST_SIZE(listSize)
{
    seq = new int[LIST_SIZE];
    // equal to:  seq = (int*) malloc(sizeof(int) * LIST_SIZE);
    len = 0;
}

SeqList::~SeqList(){
    delete[] seq; //用来释放动态分配的数组
}


//判断元素是否在顺序表中
bool SeqList::isIn(const int& data){
    for (int i = 0; i < len; ++i) {
        if (seq[i] == data) {
            return true; // 找到元素，返回true
        }
    }
    return false; // 未找到元素，返回false
}


//获取顺序表中当前元素的个数，并返回个数
int SeqList::length(){
    return len;
}


//获取指定位置的元素
int SeqList::getData(const int& location){
    if (location < 0 || location >= len) {
        throw std::out_of_range("Location out of range"); // 位置不合法，抛出异常
    }
    return seq[location]; // 返回指定位置的元素
}


//在指定位置插入元素
bool SeqList::insert(const int& data, const int& location){
    if (len == LIST_SIZE) {
        return false; // 顺序表已满，返回false
    }
    if (isIn(data)) {
        return true; // 元素已存在，返回true
    }
    if (location < 0 || location > len) {
        return false; // 位置不合法，返回false
    }

    // 将位置location及之后的元素后移
    for (int i = len; i > location; --i) {
        seq[i] = seq[i - 1];
    }
    seq[location] = data; // 插入新元素
    ++len; // 更新元素个数
    return true; // 插入成功，返回true
}


//删除指定位置的元素
bool SeqList::remove(const int& location){if (location < 0 || location >= len) {
        return false; // 位置不合法，返回false
    }

    // 将位置location之后的元素前移
    for (int i = location; i < len - 1; ++i) {
        seq[i] = seq[i + 1];
    }
    --len; // 更新元素个数
    return true; // 删除成功，返回true

}
