/*******************************************************************************
* FileName:         Haffman.h
* Author:           Name
* Student Number:   3024244XXX
* Date:             2025/11/16
* Version:          v1.1
* Description:      Data Structure Experiment #7
*******************************************************************************/

#ifndef HUFFMANTREE_H
#define HUFFMANTREE_H

#include <string>
#include <vector>
#include <queue>
#include <unordered_map>
using namespace std;

class HuffmanTree{
private:
    struct Node {
        int weight;
        char ch;          // 叶子节点对应的字符，不是叶子时为 '\0'
        Node* left;
        Node* right;
        Node(int w, char c = '\0', Node* l = nullptr, Node* r = nullptr)
                : weight(w), ch(c), left(l), right(r) {}
    };

    Node* root = nullptr;

    unordered_map<char, string> encodeTable;   // 字符 → 01串
    unordered_map<string, char> decodeTable;   // 01串 → 字符（仅用于完整匹配）

    void deleteTree(Node* node);
    void buildEncodeTable(Node* node, string path);

public:
    /**
     *  构造函数
        @name HuffmanTree(const int* Table)
        @param arg1 数字出现的频度表
        @return
        注意： 要求树的左孩子为权制较小的编码，左孩子的二进制编号为0
    */
    HuffmanTree(const int* Table);

    /**
     *  析构函数
        @name ~HuffmanTree()
        @param
        @return
    */
    ~HuffmanTree();

    /**
     *  获取message的霍夫曼编码
        @name string Encode(string)
        @param  arg1 待编码待字符串
        @return 对应的霍夫曼编码
    */
    string Encode(string message);


    /**
     *  获取message的霍夫曼解码
        @name string Decode(stirng)
        @param
        @return 解码出的内容
    */
    string Decode(string message);
};

#endif