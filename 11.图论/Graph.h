/*******************************************************************************
* FileName:         Graph.h
* Author:           Name
* Student Number:   Student_id
* Date:             2023/04/22 11:24:55
* Version:          v1.0
* Description:      Data Structure Experiment #11
*******************************************************************************/

#ifndef GRAPH_H
#define GRAPH_H
#include <vector>

using namespace std;


class Graph{
private:
    // 最大顶点数
    int max_vertices;

    // 图的邻接矩阵表示，matrix[i][j]表示顶点i到顶点j的边权重
    vector<vector<int>> matrix;

    // 边的结构体，用于Kruskal算法
    struct Edge {
        int u;      // 起点
        int v;      // 终点
        int weight; // 权重

        Edge(int u, int v, int w) : u(u), v(v), weight(w) {}
    };

    // 存储所有边的列表，用于Kruskal算法
    vector<Edge> edges;

    // 并查集相关函数，用于Kruskal算法
    int findSet(vector<int>& parent, int x);
    void unionSet(vector<int>& parent, vector<int>& rank, int x, int y);


public:
    /**
     *  类的构造函数
        @name Graph(int)
        @param  arg1 最大的定点数
        @return  
    */
    Graph(int max_v);

    /**
     *  类的析构函数
        @name ~Graph()
        @param 
        @return 
    */
    ~Graph();

    /**
     *  向图中加入(s, t)， 权重为w的双向边
        @name addedge(int, int, int)
        @param  arg1 边的顶点1
        @param  arg2 边的顶点2
        @param  arg3 边的权重
        @return  void
    */
    void addedge(int s, int t, int w);

    /**
     *  询问这张图的最小生成树(prim算法实现)
        @name int prim()
        @param
        @return  int 最小生成树的权值
    */
    int prim();

    /**
     *  询问这张图的最小生成树(kruskal实现)
        @name int kruskal()
        @param 
        @return  int 最小生成树的权值
    */
    int kruskal();
};

#endif