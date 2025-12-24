/*******************************************************************************
* FileName:         BinTree.cpp
* Author:           Your_name
* Student Number:   Student_Number
* Date:             2023/04/04 09:24:55
* Version:          v1.0
* Description:      Data Structure Experiment #8
*******************************************************************************/


#include "BinTree.h"
#include <stack>
#include <queue>
#include <algorithm>
using namespace std;

//构造函数初始化空树
BinTree::BinTree(){
    root = nullptr;
    nodeCount = 0;
}

//析构函数需要释放所有节点内存
BinTree::~BinTree(){
    if (!root) {
        return;
    }
    queue<node*> q;
    q.push(root);
    while (!q.empty()) {
        node* cur = q.front();
        q.pop();
        if (cur->left) {
            q.push(cur->left);
        }
        if (cur->right) {
            q.push(cur->right);
        }
        delete cur;
    }
    root = nullptr;
}

// 插入新节点
// val: 节点值
// parent: 父节点编号（0表示根）
// flg: -1 表示左子，1 表示右子
void BinTree::insert(int val, int parent, int flg){
    nodeCount++;
    node* newNode = new node(val, nodeCount);

    // 若 parent=0，说明是根节点
    if (parent == 0) {
        root = newNode;
        return;
    }

    // 按编号层序查找父节点
    queue<node*> q;
    q.push(root);
    while (!q.empty()) {
        node* cur = q.front();
        q.pop();
        if (cur->id == parent) {
            if (flg == -1) {
                cur->left = newNode;
            }
            else if (flg == 1) {
                cur->right = newNode;
            }
            return;
        }
        if (cur->left) {
            q.push(cur->left);
        }
        if (cur->right) {
            q.push(cur->right);
        }
    }
}

int* BinTree::p_traversal() const{
    if (!root) {
        return new int[0]; // 空树处理
    }

    int* arr = new int[nodeCount];  // 存放结果
    int index = 0;

    stack<node*> st;
    st.push(root);

    while (!st.empty()) {
        node* cur = st.top();
        st.pop();

        arr[index++] = cur->val;  // 访问根

        // 注意：先右后左压栈，这样出栈时先访问左
        if (cur->right) {
            st.push(cur->right);
        }
        if (cur->left) {
            st.push(cur->left);
        }
    }

    return arr;
}

int* BinTree::m_traversal() const{
    if (!root) {
        return new int[0];
    }

    int* arr = new int[nodeCount];
    int index = 0;

    stack<node*> st;
    node* cur = root;

    while (cur || !st.empty()) {
        // 一直向左走到底
        while (cur) {
            st.push(cur);
            cur = cur->left;
        }
        // 弹出并访问
        cur = st.top();
        st.pop();
        arr[index++] = cur->val;
        // 再转向右子树
        cur = cur->right;
    }

    return arr;
}

int* BinTree::s_traversal() const{
    if (!root) {
        return new int[0];
    }

    int* arr = new int[nodeCount];
    int index = 0;

    stack<node*> s1, s2;
    s1.push(root);

    while (!s1.empty()) {
        node* cur = s1.top();
        s1.pop();
        s2.push(cur);

        // 注意：先压左，再压右
        if (cur->left) s1.push(cur->left);
        if (cur->right) s1.push(cur->right);
    }

    // 从s2依次弹出得到后序遍历
    while (!s2.empty()) {
        arr[index++] = s2.top()->val;
        s2.pop();
    }

    return arr;
}
//统计节点数量
int BinTree::countNode() const{
    return nodeCount;
}

//层序法计算树的高度
int BinTree::height() const{
    if (!root) return 0;
    queue<node*> q;
    q.push(root);
    int level = 0;
    while (!q.empty()) {
        int size = q.size();
        while (size--) {
            node* cur = q.front();
            q.pop();
            if (cur->left) q.push(cur->left);
            if (cur->right) q.push(cur->right);
        }
        level++;
    }
    return level;
}