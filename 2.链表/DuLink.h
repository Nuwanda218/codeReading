// 自行实现双向链表

#ifndef DOUBLYLINKLIST_H
#define DOUBLYLINKLIST_H

class DuList
{
private:
    // value为节点的值，next为后继节点，prev为前驱节点
    struct node {
        int value;
        node* next;
        node* prev;
    };
    // 指向双向链表的头节点
    node* head;
    // 指向双向链表的尾节点
    node* tail;
    // 双向链表中元素的个数
    int len;

public:
    /**
        构造函数，构建一个 DuList。
        @name DuList();
        @param
        @return
    */
    DuList();

    /**
        询问DuList现有元素的个数
        @name length();
        @param
        @return int 当前双向链表包含元素的个数
    */
    int length() const;

    /**
        获取location位置的元素（从0开始标号)
        @name getData(const int&);
        @param  location 需要查询元素的位置
        @return int 双向链表在location位置的元素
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
        将双向链表进行翻转操作。
        @name converse();
        @param
        @return void
        例如， DuList开始为 1 2 3 4 5，
        则翻转后为  5 4 3 2 1
    */
    void converse();


    /**
        析构函数
        @name ~DuList();
        @param
        @return
    */
    ~DuList();
};

#endif