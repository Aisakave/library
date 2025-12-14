#pragma once
#include <iostream>
using namespace std;

#define MAXBOOKS 50      // 系统中可容纳的图书
#define MAXREADERS 30    // 系统中可容纳的读者
#define MAXBORROWED 5    // 每位读者最多可借书数量

// 图书类：描述一本书的基本信息与借还状态
class Book {
public:
    int id;        // 图书编号
    int tag;       // 删除标记(0:未删 1:已删)
    int onshelf;   // 在架标记(1:在架 0:已借)
    char name[20]; // 图书名称

    Book();
    void show();
    void setname(const char* na);
    int getid() const;
    int gettag() const;
    const char* getname() const;
    void markdel();
    void borrow();
    void giveback();
};

// 图书库：负责图书集合的增删查与文件持久化
class B_Data {
public:
    int top;
    int maxid;
    Book book[MAXBOOKS];

    B_Data();
    ~B_Data();
    void addbook(const char* name);
    void delbook(int id);
    void show();
    Book* search(int id);
};

// 读者类：记录个人信息与当前借阅的图书编号列表
class Reader {
public:
    int id;
    int tag;
    char name[20];
    int borbook[MAXBORROWED];

    Reader();
    void show();
    void setname(const char* na);
    int getid() const;
    int gettag() const;
    const char* getname() const;
    void markdel();
    int borrow(int bookid);
    int giveback(int bookid);
    int borrowedCount() const;
};

// 读者库：负责读者集合的增删查与文件持久化
class R_Data {
public:
    int top;
    int maxid;
    Reader reader[MAXREADERS];

    R_Data();
    ~R_Data();
    void addreader(const char* name);
    void delreader(int id);
    Reader* search(int id);
    void show();
    void usershow(int id);
};


