/*******************************************************************************
* FileName:         Haffman.cpp
* Author:           Your_name
* Student Number:   Student_Number
* Date:             2025/11/16
* Version:          v1.1
* Description:      Data Structure Experiment #7
*******************************************************************************/

#include "Huffman.h"


// 删除整棵树

void HuffmanTree::deleteTree(Node* node){
    if(!node) {
        return;
    }
    deleteTree(node->left);
    deleteTree(node->right);
    delete node;
}


// DFS 构建 encode 表

void HuffmanTree::buildEncodeTable(Node* node, string path){
    if(!node) {
        return;
    }
    if(node->ch != '\0'){  // 叶子
        encodeTable[node->ch] = path;
        decodeTable[path] = node->ch;
        return;
    }
    buildEncodeTable(node->left,  path + "0");
    buildEncodeTable(node->right, path + "1");
}


// 构造函数：由 26 个字母频度构建 Huffman 树

HuffmanTree::HuffmanTree(const int* Table){
    struct Cmp {
        bool operator()(Node* a, Node* b){
            return a->weight > b->weight;   // 小根堆
        }
    };

    priority_queue<Node*, vector<Node*>, Cmp> heap;//创建优先队列（最小堆）借用已有的库函数

    // 构建初始叶子结点
    for(int i = 0; i < 26; i++){
        if(Table[i] > 0){
            heap.push(new Node(Table[i], 'a' + i));
        }
    }

    // 特殊情况：如果只有一个字符
    if(heap.size() == 1){
        Node* only = heap.top(); heap.pop();
        root = new Node(only->weight, '\0', only, nullptr);
        buildEncodeTable(root, "");
        return;
    }

    // 合并构建 Huffman 树
    while(heap.size() > 1){
        Node* a = heap.top(); heap.pop();
        Node* b = heap.top(); heap.pop();

        // 左孩子权值应更小
        Node* parent;
        if(a->weight <= b->weight)
            parent = new Node(a->weight + b->weight, '\0', a, b);
        else
            parent = new Node(a->weight + b->weight, '\0', b, a);

        heap.push(parent);
    }

    root = heap.top();

    // 构建编码表
    buildEncodeTable(root, "");
}



// 析构函数
HuffmanTree::~HuffmanTree(){
    deleteTree(root);
}


// 编码

string HuffmanTree::Encode(string message){
        string out;
        for(char c : message){
            if(encodeTable.count(c))
                out += encodeTable[c];
        }
        return out;

}

// 解码

string HuffmanTree::Decode(string message) {
    string result;
    Node *cur = root;

    for (char bit: message) {
        if (bit == '0') cur = cur->left;
        else cur = cur->right;

        if (cur->ch != '\0') {     // 到达叶子
            result += cur->ch;
            cur = root;
        }
    }

    return result;
}
