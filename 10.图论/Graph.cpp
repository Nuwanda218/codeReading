/*******************************************************************************
* FileName:         Graph.cpp
* Author:           Your_name
* Student Number:   Student_Number
* Date:             2025/12/01
* Version:          v1.0
* Description:      Data Structure Experiment #10
*******************************************************************************/

#include "Graph.h"
#include <queue>
#include <limits>

// 构造函数：初始化图，顶点编号从1到v
Graph::Graph(int v){
    if (v > 0) {
        vertices.resize(v + 1); // 顶点编号从1到v，所以需要v+1个空间
    }
}

// 析构函数：释放所有动态分配的边
Graph::~Graph() {
    // 遍历所有顶点
    for (auto& vertex : vertices) {
        // 从当前顶点的头边开始
        Edge* current = vertex.head;
        //遍历该顶点的所有边
        while (current != nullptr) {
            Edge* next = current->next;
            delete current;
            current = next;
        }
    }
}

// 添加边：从s到t的边，权重为w
void Graph::addedge(int s, int t, int w) {
    if (s < 1 || s > vertices.size() - 1 || t < 1 || t > vertices.size() - 1) {
        throw out_of_range("Vertex index out of range.");
    }
    // 添加从s到t的边
    vertices[s].head = new Edge(t, w, vertices[s].head);//顶点的第一条边变成新添加的边，原本的第一条边变成新边的下一条边
    vertices[s].outDegree++; // 更新s的出度
    vertices[t].inDegree++; // 更新t的入度
}

// 获取顶点的入度
int Graph::getInDegree(int v) {
    if (v < 1 || v > vertices.size() - 1) {
        throw out_of_range("Vertex index out of range.");
    }
    return vertices[v].inDegree;
}

// 获取顶点的出度
int Graph::getOutDegree(int v) {
    if (v < 1 || v > vertices.size() - 1) {
        throw out_of_range("Vertex index out of range.");
    }
    return vertices[v].outDegree;
}

// 检查是否存在从s到t的直接边
int Graph::access(int s, int t) {
    if (s < 1 || s > vertices.size() - 1 || t < 1 || t > vertices.size() - 1) {
        throw out_of_range("Vertex index out of range.");
    }
    Edge* current = vertices[s].head;
    while (current != nullptr) {
        if (current->to == t) {
            return current->weight; // 找到直接连接的边，返回权重
        }
        current = current->next;
    }
    return -1; // 没有直接连接的边
}

// 获取从s到t的最短路径长度（边的数量）
int Graph::getDist(int s, int t) {
    // 检查顶点编号是否在有效范围内
    if (s < 1 || s > vertices.size() - 1 || t < 1 || t > vertices.size() - 1) {
        throw out_of_range("Vertex index out of range.");
    }
    // 标记访问过的顶点
    vector<bool> visited(vertices.size(), false);

    // 存储顶点和到达该顶点的距离
    queue<pair<int, int>> q;

    // 从起点s开始，初始距离为0
    q.push({s, 0});
    visited[s] = true;


    while (!q.empty()) {
        // 获取队列的第一个元素
        auto temp = q.front();
        q.pop(); // 移除队列的第一个元素

        // 获取顶点编号和距离
        int current = temp.first;
        int dist = temp.second;

        // 如果当前顶点是目标顶点t，返回距离
        if (current == t) {
            return dist;
        }

        // 遍历当前顶点的所有邻接边
        Edge* edge = vertices[current].head;
        while (edge != nullptr) {
            // 如果邻接顶点未被访问过
            if (!visited[edge->to]) {
                visited[edge->to] = true; // 标记为已访问
                q.push({edge->to, dist + 1}); // 将邻接顶点加入队列，距离加1
            }
            edge = edge->next; // 移动到下一条边
        }
    }

    // 如果队列为空且未找到目标顶点t，返回-1
    return -1;
}