/*******************************************************************************
* FileName:         SPMatrix.h
* Author:           Your_Name
* Student Number:   3022244xxx
* Date:             2023/03/30 11:24:55
* Version:          v1.0
* Description:      Data Structure Experiment #6
*                   注意： 1. 矩阵i, j 下标默认从0开始
*
*******************************************************************************/

#ifndef SPMATRIX_H
#define SPMATRIX_H
#include <vector>
#include <algorithm>

using namespace std;

struct Triple {
    int row;   // 行号
    int col;   // 列号
    int value; // 值
};

class SPMatrix{
private:
    int rows;           // 矩阵的行数
    int cols;           // 矩阵的列数
    vector<Triple> data; // 存储非零元素的三元组
    int max_elements;   // 最大非零元素数量

    // 辅助函数：找到指定位置的三元组
    vector<Triple>::iterator findTriple(int i, int j) {
        return std::find_if(data.begin(), data.end(), [i, j](const Triple& t) {
            return t.row == i && t.col == j;
        });
    }

public:

    /**
        稀疏矩阵 构造函数， 构造行为rows， 列为cols的稀疏矩阵，元素最多为max_elements的矩阵
        @name SPMatrix(int, int, int);
        @param arg1 矩阵的行数
	    @param arg2 矩阵的列数
        @return 

    */
    SPMatrix(int r, int c, int max_elements);
    /**
        稀疏矩阵 构造函数， 构造行为rows， 列为cols的稀疏矩阵
        @name SPMatrix(int r, int c);
        @param arg1 矩阵的行数
	    @param arg2 矩阵的列数
        @return 
    */
    SPMatrix(int r, int c);


    virtual ~SPMatrix();


    /**
        指定第i行第j列的数字为val ()
        @name void set(int i, int j, int val);
        @param arg1 目标行
	    @param arg2 目标列
	    @param arg3 需要设定的数字
        @return  void
    */
    void set(int i, int j, int val);


    /**
        获取第i行第j列位置的值，如果三元表中没有，则默认为0
        @name void get(int i, int j);
        @param arg1 目标行
	    @param arg2 目标列
        @return  int (i, j)中储存的值
    */
    int get(int i, int j)const;
    
    /**
        重载矩阵的转置
        @name void rotate();
        @return  void
    */
    void rotate();


    /**
        重载矩阵的加法
        @name SPMatrix operator+(const SPMatrix& b);
        @param arg1 需要加上的矩阵
        @return  SPMatrix 相加的结果
    */
    SPMatrix operator+(const SPMatrix& b);
    SPMatrix operator-(const SPMatrix& b);

    SPMatrix operator*(const SPMatrix& c);

};
#endif