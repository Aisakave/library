#pragma execution_character_set("utf-8")
#define _CRT_SECURE_NO_WARNINGS
#include "database.h"
#include <cstring>
#include <cstdio>

/* ===== Book ===== */
Book::Book() {
    id = 0;
    tag = 0;
    onshelf = 1;
    strcpy(name, "");
}

void Book::show() {
    cout << "图书编号:" << id
        << " 书名:" << name
        << " 状态:" << (onshelf ? "在架" : "已借") << endl;
}

void Book::setname(const char* na) { strcpy(name, na); }
int Book::getid() const { return id; }
int Book::gettag() const { return tag; }
const char* Book::getname() const { return name; }
void Book::markdel() { tag = 1; }

void Book::borrow() {
    if (onshelf == 1) onshelf = 0;
}

void Book::giveback() {
    if (onshelf == 0) onshelf = 1;
}

/* ===== B_Data ===== */
B_Data::B_Data() {
    top = 0;
    maxid = 0;
    FILE* fp = fopen("book.txt", "r");
    if (fp) {
        while (top < MAXBOOKS) {
            Book b; char nm[64] = { 0 };
            int ok = fscanf(fp, "%d %d %d %63s", &b.id, &b.tag, &b.onshelf, nm);
            if (ok != 4) break;
            strncpy(b.name, nm, sizeof(b.name) - 1);
            book[top++] = b;
            if (b.id > maxid) maxid = b.id;
        }
        fclose(fp);
    }
}

B_Data::~B_Data() {
    FILE* fp = fopen("book.txt", "w");
    if (fp) {
        for (int i = 0; i < top; ++i) {
            fprintf(fp, "%d %d %d %s\n", book[i].id, book[i].tag, book[i].onshelf, book[i].name);
        }
        fclose(fp);
    }
}

void B_Data::addbook(const char* na) {
    book[top].id = ++maxid;
    book[top].tag = 0;
    book[top].onshelf = 1;
    strcpy(book[top].name, na);
    top++;
}

void B_Data::delbook(int id) {
    Book* b = search(id);
    if (b) b->markdel();
}

void B_Data::show() {
    for (int i = 0; i < top; i++) {
        if (book[i].tag == 0)
            book[i].show();
    }
}

Book* B_Data::search(int id) {
    for (int i = 0; i < top; i++) {
        if (book[i].id == id && book[i].tag == 0)
            return &book[i];
    }
    return NULL;
}

/* ===== Reader ===== */
Reader::Reader() {
    id = 0;
    tag = 0;
    strcpy(name, "");
    for (int i = 0; i < MAXBORROWED; ++i) borbook[i] = 0;
}

void Reader::show() {
    cout << "读者编号:" << id << " 姓名:" << name << " 借阅:";
    int cnt = 0;
    for (int i = 0; i < MAXBORROWED; ++i) if (borbook[i]) { cout << borbook[i] << " "; ++cnt; }
    if (cnt == 0) cout << "无";
    cout << endl;
}

void Reader::setname(const char* na) { strcpy(name, na); }
int Reader::getid() const { return id; }
int Reader::gettag() const { return tag; }
const char* Reader::getname() const { return name; }
void Reader::markdel() { tag = 1; }
int Reader::borrowedCount() const { int c = 0; for (int i = 0;i < MAXBORROWED;++i) if (borbook[i]) ++c; return c; }

int Reader::borrow(int bookid) {
    for (int i = 0; i < MAXBORROWED; ++i) {
        if (borbook[i] == 0) { borbook[i] = bookid; return 1; }
    }
    return 0;
}

int Reader::giveback(int bookid) {
    for (int i = 0; i < MAXBORROWED; ++i) {
        if (borbook[i] == bookid) { borbook[i] = 0; return 1; }
    }
    return 0;
}

/* ===== R_Data ===== */
R_Data::R_Data() {
    top = 0;
    maxid = 0;
    FILE* fp = fopen("reader.txt", "r");
    if (fp) {
        while (top < MAXREADERS) {
            Reader r; char nm[64] = { 0 }; int borrowCnt = 0;
            int ok = fscanf(fp, "%d %d %63s %d", &r.id, &r.tag, nm, &borrowCnt);
            if (ok != 4) break;
            strncpy(r.name, nm, sizeof(r.name) - 1);
            for (int i = 0; i < MAXBORROWED; ++i) r.borbook[i] = 0;
            for (int i = 0; i < borrowCnt && i < MAXBORROWED; ++i) {
                int bid = 0; if (fscanf(fp, "%d", &bid) == 1) r.borbook[i] = bid;
            }
            reader[top++] = r;
            if (r.id > maxid) maxid = r.id;
        }
        fclose(fp);
    }
}

R_Data::~R_Data() {
    FILE* fp = fopen("reader.txt", "w");
    if (fp) {
        for (int i = 0; i < top; ++i) {
            int cnt = reader[i].borrowedCount();
            fprintf(fp, "%d %d %s %d", reader[i].id, reader[i].tag, reader[i].name, cnt);
            for (int j = 0; j < MAXBORROWED; ++j) if (reader[i].borbook[j]) fprintf(fp, " %d", reader[i].borbook[j]);
            fprintf(fp, "\n");
        }
        fclose(fp);
    }
}

void R_Data::addreader(const char* na) {
    reader[top].id = ++maxid;
    reader[top].tag = 0;
    strcpy(reader[top].name, na);
    top++;
}

void R_Data::delreader(int id) {
    Reader* r = search(id);
    if (r) r->markdel();
}

Reader* R_Data::search(int id) {
    for (int i = 0; i < top; i++) {
        if (reader[i].id == id && reader[i].tag == 0)
            return &reader[i];
    }
    return NULL;
}

void R_Data::show() {
    for (int i = 0; i < top; i++) {
        if (reader[i].tag == 0)
            reader[i].show();
    }
}

void R_Data::usershow(int readerid) {
    Reader* r = search(readerid);
    if (r) r->show();
}
