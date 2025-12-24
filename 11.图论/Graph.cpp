/*******************************************************************************
* FileName:         Graph.cpp
* Author:           Your_name
* Student Number:   Student_Number
* Date:             2023/04/22 09:24:55
* Version:          v1.0
* Description:      Data Structure Experiment #11
*******************************************************************************/

#include "Graph.h"
#include <vector>
#include <climits>
#include <algorithm>
#include <limits>

using namespace std;

Graph::Graph(int max_v){
    max_vertices = max_v;
    matrix.resize(max_v, vector<int>(max_v, numeric_limits<int>::max())); // 初始化邻接矩阵为无穷大
    for (int i = 0; i < max_v; ++i) {
        matrix[i][i] = 0; // 顶点到自身的权重为0
    }
}

Graph::~Graph(){
    // 使用vector，自动释放内存，无需手动释放
}

void Graph::addedge(int s, int t, int w) {
    // 检查顶点是否在有效范围内
    if (s < 1 || s > max_vertices || t < 1 || t > max_vertices) {
        return;
    }

    // 在邻接矩阵中添加双向边
    matrix[s - 1][t - 1] = w;
    matrix[t - 1][s - 1] = w;

    // 将边添加到边列表中（用于Kruskal算法）
    edges.push_back(Edge(s - 1, t - 1, w));

}


int Graph::prim(){
// 如果图没有顶点，返回0
    if (max_vertices == 0) {
        return 0;
    }

    // 用于标记顶点是否已加入最小生成树
    vector<bool> inMST(max_vertices, false);

    // 存储顶点到当前最小生成树的最小权重
    vector<int> minWeight(max_vertices, INT_MAX);

    // 从顶点0开始构建最小生成树
    minWeight[0] = 0;
    int totalWeight = 0;

    // 循环max_vertices次，每次将一个顶点加入MST
    for (int i = 0; i < max_vertices; ++i) {
        // 寻找当前不在MST中且具有最小minWeight的顶点
        int u = -1;
        int minW = INT_MAX;

        for (int v = 0; v < max_vertices; ++v) {
            if (!inMST[v] && minWeight[v] < minW) {
                minW = minWeight[v];
                u = v;
            }
        }

        // 如果没有找到，说明图不连通
        if (u == -1) {
            break;
        }

        // 将顶点u加入MST
        inMST[u] = true;
        totalWeight += minWeight[u];

        // 更新与新加入顶点相邻的顶点的minWeight值
        for (int v = 0; v < max_vertices; ++v) {
            if (!inMST[v] && matrix[u][v] != INT_MAX && matrix[u][v] < minWeight[v]) {
                minWeight[v] = matrix[u][v];
            }
        }
    }

    // 检查所有顶点是否都加入了MST
    for (int i = 0; i < max_vertices; ++i) {
        if (!inMST[i]) {
            // 图不连通，无法生成最小生成树
            return -1;
        }
    }

    return totalWeight;
}

/**
 * 并查集：查找根节点（路径压缩优化）
 * @param parent 父节点数组
 * @param x 要查找的元素
 * @return 元素的根节点
 */
int Graph::findSet(std::vector<int>& parent, int x) {
    if (parent[x] != x) {
        parent[x] = findSet(parent, parent[x]);  // 路径压缩
    }
    return parent[x];
}

/**
 * 并查集：合并两个集合（按秩合并优化）
 * @param parent 父节点数组
 * @param rank 秩数组
 * @param x 元素1
 * @param y 元素2
 */
void Graph::unionSet(vector<int>& parent, vector<int>& rank, int x, int y) {
    int rootX = findSet(parent, x);
    int rootY = findSet(parent, y);

    if (rootX != rootY) {
        // 按秩合并：将秩较小的树合并到秩较大的树下
        if (rank[rootX] < rank[rootY]) {
            parent[rootX] = rootY;
        } else if (rank[rootX] > rank[rootY]) {
            parent[rootY] = rootX;
        } else {
            // 秩相等时，任意合并，并增加秩
            parent[rootY] = rootX;
            rank[rootX]++;
        }
    }
}

int Graph::kruskal(){
    // 如果图没有顶点，返回0
    if (max_vertices == 0) {
        return 0;
    }

    // 用于并查集的父节点数组和秩数组
    vector<int> parent(max_vertices);
    vector<int> rank(max_vertices, 0);

    // 初始化并查集，每个顶点自成一个集合
    for (int i = 0; i < max_vertices; ++i) {
        parent[i] = i;
    }

    // 按边的权重从小到大排序
    sort(edges.begin(), edges.end(),
              [](const Edge& a, const Edge& b) {
                  return a.weight < b.weight;
              });

    int totalWeight = 0;
    int edgesSelected = 0;

    // 遍历所有边
    for (const auto& edge : edges) {
        // 如果已选出max_vertices-1条边，算法结束
        if (edgesSelected == max_vertices - 1) {
            break;
        }

        // 检查边的两个顶点是否属于同一集合
        int rootU = findSet(parent, edge.u);
        int rootV = findSet(parent, edge.v);

        if (rootU != rootV) {
            // 不属于同一集合，将边加入最小生成树
            totalWeight += edge.weight;
            edgesSelected++;
            unionSet(parent, rank, rootU, rootV);
        }
    }

    // 检查是否选出了足够的边（连通图应有max_vertices-1条边）
    if (edgesSelected != max_vertices - 1) {
        // 图不连通，无法生成最小生成树
        return -1;
    }

    return totalWeight;

}