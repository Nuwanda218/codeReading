/*******************************************************************************
* FileName:         Graph.cpp
* Author:           Your_name
* Student Number:   Student_Number
* Date:             2023/04/29 09:24:55
* Version:          v1.0
* Description:      Data Structure Experiment #12
*******************************************************************************/

#include "Graph.h"#include <vector>
#include <algorithm>

using namespace std;


Graph::Graph(int max_v){
    max_vertices = max_v;
    adjList.resize(max_vertices);
    inDegree.resize(max_vertices, 0);

}

Graph::~Graph(){
    // 使用vector，自动释放内存，无需手动释放

}

void Graph::addedge(int s, int t, int w){
    // 参数检查
    if (s < 1 || s > max_vertices || t < 1 || t > max_vertices) {
        return;
    }

    // 添加边到邻接表
    adjList[s - 1].push_back(make_pair(t - 1 , w));

    // 更新终点的入度
    inDegree[t - 1]++;

}

int Graph::getV(){
    return max_vertices;

}

/*
 *  * 算法步骤：
 * 1. 将所有入度为0的顶点入队
 * 2. 当队列不为空时：
 *    a. 取出队首顶点
 *    b. 将该顶点加入结果
 *    c. 遍历该顶点的所有邻接点，将其入度减1
 *    d. 如果邻接点入度变为0，则入队
 * 3. 如果结果中的顶点数不等于总顶点数，说明存在环，返回空指针
 */
//拓扑排序主函数
int* Graph::topological() {
    // 创建入度副本，避免修改原入度数组
    vector<int> tempInDegree = inDegree;

    // 队列用于存储入度为0的顶点
    queue<int> zeroInDegreeQueue;

    // 结果数组
    int* result = new int[max_vertices];
    int count = 0;  // 已排序的顶点数

    // 将所有入度为0的顶点入队
    for (int i = 0; i < max_vertices; i++) {
        if (tempInDegree[i] == 0) {
            zeroInDegreeQueue.push(i);
        }
    }

    // 拓扑排序主循环
    while (!zeroInDegreeQueue.empty()) {
        // 取出队首顶点
        int currentVertex = zeroInDegreeQueue.front();
        zeroInDegreeQueue.pop();

        // 将当前顶点加入结果
        result[count++] = currentVertex;

        // 遍历当前顶点的所有邻接点
        for (auto& neighbor : adjList[currentVertex]) {
            int neighborVertex = neighbor.first;

            // 将邻接点的入度减1
            tempInDegree[neighborVertex]--;

            // 如果邻接点入度变为0，入队
            if (tempInDegree[neighborVertex] == 0) {
                zeroInDegreeQueue.push(neighborVertex);
            }
        }
    }

    // 检查是否存在环（即是否有顶点没有被排序）
    if (count != max_vertices) {
        // 存在环，返回空指针
        delete[] result;
        return nullptr;
    }
    for (int i = 0; i < count; i++) {
        result[i]++;  // 将0-based转换为1-based
    }

    return result;
}


/*
算法步骤：
 * 1. 进行拓扑排序，得到拓扑序列
 * 2. 计算每个顶点的最早开始时间ve
 * 3. 计算每个顶点的最晚开始时间vl
 * 4. 计算每个活动的最早开始时间和最晚开始时间
 * 5. 找出关键活动（最早开始时间=最晚开始时间的活动）
 * 6. 收集关键活动涉及的节点
 */
int* Graph::ka(){
    // 先进行拓扑排序
    int* topoOrder = topological();
    if (topoOrder == nullptr) {
        // 存在环，无法进行关键路径分析
        return nullptr;
    }

    // 将1-based拓扑序列转换为0-based用于内部计算
    vector<int> topoOrder_0based(max_vertices);
    for (int i = 0; i < max_vertices; i++) {
        topoOrder_0based[i] = topoOrder[i] - 1;
    }

    // 初始化最早开始时间和最晚开始时间数组
    vector<int> ve(max_vertices, 0);  // 最早开始时间
    vector<int> vl(max_vertices, 0);  // 最晚开始时间

    // 1. 计算最早开始时间ve（正向拓扑排序）
    for (int i = 0; i < max_vertices; i++) {
        int currentVertex = topoOrder_0based[i];

        // 遍历当前顶点的所有邻接点
        for (auto& neighbor : adjList[currentVertex]) {
            int neighborVertex = neighbor.first;
            int weight = neighbor.second;

            // 更新邻接点的最早开始时间
            if (ve[currentVertex] + weight > ve[neighborVertex]) {
                ve[neighborVertex] = ve[currentVertex] + weight;
            }
        }
    }

    // 找到最大的最早开始时间（即关键路径长度）
    int maxVe = 0;
    for (int i = 0; i < max_vertices; i++) {
        if (ve[i] > maxVe) {
            maxVe = ve[i];
        }
    }

    // 2. 计算最晚开始时间vl（逆向拓扑排序）
    // 初始化所有顶点的最晚开始时间为关键路径长度
    // 注意：这里需要先全部初始化为maxVe，然后再逆向计算
    for (int i = 0; i < max_vertices; i++) {
        vl[i] = maxVe;
    }

    // 逆向遍历拓扑序列
    for (int i = max_vertices - 1; i >= 0; i--) {
        int currentVertex = topoOrder_0based[i];

        // 如果当前顶点没有后继，则vl[currentVertex]保持不变
        if (adjList[currentVertex].empty()) {
            // 对于没有后继的顶点（汇点），vl应等于ve
            vl[currentVertex] = maxVe;
        }

        // 遍历当前顶点的所有邻接点
        for (auto& neighbor : adjList[currentVertex]) {
            int neighborVertex = neighbor.first;
            int weight = neighbor.second;

            // 更新当前顶点的最晚开始时间
            if (vl[neighborVertex] - weight < vl[currentVertex]) {
                vl[currentVertex] = vl[neighborVertex] - weight;
            }
        }
    }

    // 3. 收集关键节点（关键路径上的顶点）
    // 顶点是关键节点（关键事件）当且仅当ve[i] == vl[i]
    vector<int> criticalVertices;

    for (int i = 0; i < max_vertices; i++) {
        if (ve[i] == vl[i]) {
            criticalVertices.push_back(i);
        }
    }

    // 4. 创建结果数组
    int* result = new int[criticalVertices.size() + 1];  // +1是为了在末尾添加-1作为结束标志

    // 将关键节点复制到结果数组，并转换为1-based
    for (size_t i = 0; i < criticalVertices.size(); i++) {
        result[i] = criticalVertices[i] + 1;
    }

    // 在末尾添加-1作为结束标志
    result[criticalVertices.size()] = -1;

    // 释放拓扑排序结果数组
    delete[] topoOrder;

    return result;
}