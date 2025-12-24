/*******************************************************************************
* FileName:         SPMatrix.cpp
* Author:           Your_name
* Student Number:   3022244XXX
* Date:             2023/03/30 11:24:55
* Version:          v1.0
* Description:      Data Structure Experiment #6
*
*******************************************************************************/

#include "SPMatrix.h"
#include <iostream>
#include <vector>
#include <algorithm>



// 构造函数：构造一个 r 行 c 列的稀疏矩阵
SPMatrix::SPMatrix(int r, int c) :

rows(r),
cols(c),
max_elements(r * c * 0.05),
data() {}

// 构造函数：构造一个 r 行 c 列，最大非零元素数量为 max_element 的稀疏矩阵
SPMatrix::SPMatrix(int r, int c, int max_element) :

rows(r),
cols(c),
max_elements(max_element),
data() {}

// 析构函数
SPMatrix::~SPMatrix() {}

// 获取矩阵中第 i 行第 j 列的值
int SPMatrix::get(int i, int j) const {
    for (const auto& triple : data) {
        if (triple.row == i && triple.col == j) {
            return triple.value;
        }
    }
    return 0; // 如果没有找到，返回 0
}

// 设置矩阵中第 i 行第 j 列的值
void SPMatrix::set(int i, int j, int val) {
    if (i < 0 || i >= rows || j < 0 || j >= cols) {
        cerr << "Index out of bounds" << endl;
        return;
    }

    // 在 data 中查找是否已存在 (i, j)
    auto it = findTriple(i, j);

    // 若设置为 0，则删除该三元组
    if (val == 0) {
        if (it != data.end()) {
            data.erase(it); // 如果设置为 0，移除该元素
        }
    } else {
        if (it != data.end()) {
            it->value = val; // 更新现有值
        } else {
            if (data.size() < max_elements) {
                data.push_back({i, j, val}); // 添加新元素
            } else {
                cerr << "Exceeds maximum number of elements" << endl;
            }
        }
    }
}

// 矩阵转置
void SPMatrix::rotate() {
    vector<Triple> transposed_data;
    for (const auto& triple : data) {
        transposed_data.push_back({triple.col, triple.row, triple.value});
    }
    data = transposed_data;
    swap(rows, cols); // 交换行数和列数
}

// 矩阵加法
//返回当前矩阵与矩阵 b 的和
SPMatrix SPMatrix::operator+(const SPMatrix& b) {
    // 若维度不匹配，无法执行加法
    if (rows != b.rows || cols != b.cols) {
        return SPMatrix(rows, cols); // 返回一个空矩阵
    }
    // 创建结果矩阵
    SPMatrix result(rows, cols);


    // 1. 遍历当前矩阵的非零元素并加入 b 中对应位置的值
    //    对每个 a(i,j)，计算：result(i,j) = a(i,j) + b(i,j)
    for (const auto& triple : data) {
        result.set(triple.row, triple.col,
                   triple.value + b.get(triple.row, triple.col));
    }

    // 2. 遍历 b 的元素，把 result 中目前为 0 而在 b 中非零的部分补上
    //    避免重复计算已经处理过的坐标
    for (const auto& triple : b.data) {
        if (result.get(triple.row, triple.col) == 0) {
            result.set(triple.row, triple.col, triple.value);
        }
    }


    return result;
}

// 矩阵减法
SPMatrix SPMatrix::operator-(const SPMatrix& b) {
    // 尺寸不一致则无法相减
    if (rows != b.rows || cols != b.cols) {
        return SPMatrix(rows, cols); // 返回一个空矩阵
    }

    SPMatrix result(rows, cols);
    // 1. 对本矩阵的非零项，执行：result(i,j) = a(i,j) - b(i,j)
    for (const auto& triple : data) {
        result.set(triple.row, triple.col,
                   triple.value - b.get(triple.row, triple.col));
    }

    // 2. 对 b 中非零而 result 中为 0 的项补充：0 - b(i,j) = -b(i,j)
    for (const auto& triple : b.data) {
        if (result.get(triple.row, triple.col) == 0) {
            result.set(triple.row, triple.col, -triple.value);
        }
    }
    return result;
}

// 矩阵乘法返回当前矩阵 A 与矩阵 C 的乘积
// 要求：A.cols == C.rows
SPMatrix SPMatrix::operator*(const SPMatrix& c) {
    // 若列/行不相容，无法相乘
    if (cols != c.rows) {
        return SPMatrix(rows, c.cols); // 返回一个空矩阵
    }

    SPMatrix result(rows, c.cols);
    // 经典三元组稀疏矩阵乘法：
    // 遍历 A 的每个非零元素 a(i,k)，再遍历 C 的每个非零元素 c(k,j)
    // 若 k 相同，则产生贡献：result(i,j) += a(i,k) * c(k,j)
    for (const auto& a_triple : data) {
        for (const auto& c_triple : c.data) {
            // 若 A 的列 == C 的行，则两项可以相乘
            if (a_triple.col == c_triple.row) {
                int val = a_triple.value * c_triple.value;

                // result(i,j) 累积乘积
                result.set(
                        a_triple.row,
                        c_triple.col,
                        result.get(a_triple.row, c_triple.col) + val
                );
            }
        }
    }
    return result;
}