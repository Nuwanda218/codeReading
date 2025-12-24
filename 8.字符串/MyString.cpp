/*******************************************************************************
* FileName:         MyString.cpp
* Author:           Your_Name
* Student Number:   3022244xxx
* Date:             2023/03/23 11:24:55
* Version:          v1.0
* Description:      Data Structure Experiment #5
*                   完成程度：
*                       简要说一下自己写了多少，完成了哪些函数
*******************************************************************************/
#include <cstdio>
#include <cstdlib>
#include "MyString.h"
#include <cstring>
#include <algorithm>
using namespace std;

// 辅助函数：计算字符串长度
int MyString::calculateLength(const char* str) {
    int len = 0;
    while (str[len] != '\0') {
        len++;
    }
    return len;
}

// 辅助函数：KMP算法的前缀函数
void MyString::computeLPSArray(const char* pattern, int M, int* lps) {
    int len = 0;
    lps[0] = 0;
    int i = 1;
    while (i < M) {
        if (pattern[i] == pattern[len]) {
            len++;
            lps[i] = len;
            i++;
        } else {
            if (len != 0) {
                len = lps[len - 1];
            } else {
                lps[i] = 0;
                i++;
            }
        }
    }
}


//构造函数
MyString::MyString(const char* str){
    size = calculateLength(str);
    capacity = size + 1; //字符串末尾是'\0'
    data = new char[capacity];
    copy(str, str + size + 1, data); //把字符串存到data


}

//析构函数
MyString::~MyString(){
    delete[] data;
}

//获取字符串长度
int MyString::length() const{
    return size;
}

//替换字符串
void MyString::replace(const char* replace, int loc){
    int strLen = calculateLength(replace); //进行替换的串的长度
    int oldLen = size; //原串长度

    // 检查location是否有效
    if (loc < 0) {
        fprintf(stderr, "Invalid location for replacement.\n");
        return;
    }

    // 计算新字符串长度
    size = loc + strLen + (oldLen - loc);

    // 重新分配内存
    char* newData = new char[size + 1];  // 额外的1用于存储'\0'
    copy(data, data + loc, newData);  // 复制前半部分
    copy(replace, replace + strLen, newData + loc);  // 复制替换部分
    copy(data + loc, data + oldLen + 1, newData + loc + strLen);  // 复制后半部分

    delete[] data;  // 释放旧内存
    data = newData;  // 更新指针

}

// 查找子串位置（使用KMP算法）
int MyString::find(const char* str) const{
    int M = calculateLength(str);
    int N = size;

    if (M == 0 || N == 0) {
        return -1;
    }

    int* lps = new int[M];
    computeLPSArray(str, M, lps);

    int i = 0;  // index for data
    int j = 0;  // index for str
    while (i < N) {
        if (data[i] == str[j]) {
            i++;
            j++;
        }

        if (j == M) {
            delete[] lps;
            return i - j;  // found
        } else if (i < N && data[i] != str[j]) {
            if (j != 0) {
                j = lps[j - 1];
            } else {
                i++;
            }
        }
    }

    delete[] lps;
    return -1;  // not found
}

// 返回C风格字符串
const char* MyString::c_string() const{
    return data;
}