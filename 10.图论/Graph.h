/*******************************************************************************
* FileName:         Graph.h
* Author:           Name
* Student Number:   3024244xxx
* Version:          v1.0
* Description:      Data Structure Experiment #10
*                   注意： 
*******************************************************************************/

#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <stdexcept>

using namespace std;

class Graph{
private:
    struct Edge {
        int to;    // 边的目标顶点
        int weight; // 边的权重
        Edge* next; // 指向下一个边的指针

        Edge(int t, int w, Edge* n) : to(t), weight(w), next(n) {}
    };

    struct Vertex {
        Edge* head; // 指向该顶点的第一条边
        int inDegree; // 顶点的入度
        int outDegree; // 顶点的出度

        Vertex() : head(nullptr), inDegree(0), outDegree(0) {}
    };

    vector<Vertex> vertices; // 顶点数组
public:
    /**
     *  初始化一张有向图
        @name Graph(int max_v)
        @param arg1  图中最多的节点数
        @return
    */
    Graph(int max_v);


    /**
     *  析构函数
        @name ~Graph()
        @param
        @return
    */
    ~Graph();


    /**
     *  添加一条s到t，权重为w的边
        @name void addedge(int, int, int)
        @param arg1  边的起始节点
        @param arg2  边的终止节点
        @param arg3  边的权重
        @return
    */
    void addedge(int s, int t, int w);


    /**
     *  获得一个顶点的出度
        @name getOutDegree(int)
        @param arg1 需要获取出度的节点
        @return
    */
    int getOutDegree(int v);

    /**
     *  获得一个顶点的入度
        @name getInDegree(int)
        @param arg1 需要获取入度的节点
        @return
    */
    int getInDegree(int v);


    /**
     *  判断s到t是否有直接连接的边，如果有，则返回边的长度，如果没有则返回-1
        @name  int access(int, int)
        @param arg1 起始顶点
        @param arg2 终止顶点
        @return 相连边的长度
    */
    int access(int s, int t);

    /**
     *  判断s到t是否有直接连接的边，如果有，则返回边的长度，如果没有则返回-1
        @name  int access(int, int)
        @param arg1 起始顶点
        @param arg2 终止顶点
        @return 相连边的长度
    */
    int getDist(int s, int t);
};


#endif