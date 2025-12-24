//自行实现循环链表

#ifndef CIRCULARLINKLIST_H
#define CIRCULARLINKLIST_H

class CycList
{
private:
    // value为节点的值，next为后继节点
    struct node {
        int value;
        node* next;
    };
    // 指向循环链表的尾节点
    node* tail;
    // 循环链表中元素的个数
    int len;

public:
    /**
        构造函数，构建一个 CycList。
        @name CycList();
        @param
        @return
    */
    CycList();

    /**
        询问CycList现有元素的个数
        @name length();
        @param
        @return int 当前循环链表包含元素的个数
    */
    int length() const;

    /**
        获取location位置的元素（从0开始标号)
        @name getData(const int&);
        @param  location 需要查询元素的位置
        @return int 循环链表在location位置的元素
    */
    int getData(const int& location) const;

    /**
        插入元素
        @name insert(const int&, const int&);
        @param  data        需要插入的元素
                location    插入元素的位置
        @return void
    */
    void insert(const int& data, const int& location);

    /**
        删除位于location的元素
        @name remove(const int&);
        @param  location 需要删除元素的位置
        @return bool    true 删除成功，false删除失败
    */
    bool remove(const int& location);

    /**
        将循环链表进行翻转操作。
        @name converse();
        @param
        @return void
        例如， CycList开始为 1 2 3 4 5，
        则翻转后为  5 4 3 2 1
    */
    void converse();

    /**
        析构函数
        @name ~CycList();
        @param
        @return
    */
    ~CycList();
};

#endif