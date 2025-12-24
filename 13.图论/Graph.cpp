/*******************************************************************************
* FileName:         Graph.cpp
* Author:           Your_name
* Student Number:   Student_Number
* Date:             2025/12/15 09:24:55
* Version:          v1.0
* Description:      Data Structure Experiment #13
*******************************************************************************/

#include "Graph.h"

Graph::Graph(int max_v){
    max_vertices = max_v;
    adjList.resize(max_vertices);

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



}

int Graph::getV(){
    return max_vertices;

}

int* Graph::dijkstra() {
    int start = 0; // 起点为 0（对应输入中的 1）
    int n = max_vertices;

    // 初始化最短路径数组，所有顶点的最短路径初始化为 -1（表示不可达）
    int* dist = new int[n];
    for (int i = 0; i < n; ++i) {
        dist[i] = -1;
    }

    // 使用优先队列，存储 <距离，顶点> 对
    priority_queue<
            pair<int, int>,
            vector<pair<int, int>>,
            greater<pair<int, int>>
            > pq;

    // 起点距离为 0
    dist[start] = 0;
    pq.push(make_pair(0, start));

    while (!pq.empty()) {
        // 取出当前距离最小的顶点
        int u = pq.top().second;//顶点
        int d = pq.top().first;//距离
        pq.pop();

        // 如果当前顶点的距离已经确定，跳过
        if (dist[u] < d) {
            continue;
        }

        // 遍历所有邻接点
        for (auto& edge : adjList[u]) {
            int v = edge.first;   // 邻接点
            int weight = edge.second; // 边的权重

            // 如果通过 u 到达 v 的路径更短，更新 v 的最短路径
            if (dist[u] + weight < dist[v] || dist[v] == -1) {
                dist[v] = dist[u] + weight;
                pq.push(make_pair(dist[v], v));
            }
        }
    }

    return dist;
}