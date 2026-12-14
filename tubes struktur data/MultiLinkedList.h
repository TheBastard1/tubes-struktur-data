#ifndef MULTILINKEDLIST_H
#define MULTILINKEDLIST_H

#include "Mahasiswa.h"

class MultiLinkedList {
private:
    NodeMahasiswa* firstParent;

public:
    MultiLinkedList();
    ~MultiLinkedList();

    int hitungTotalSKS(NodeMahasiswa* parent);

    //Parent (Mahasiswa)
    NodeMahasiswa* createParent(string nim, string nama, string jurusan);
    NodeMahasiswa* findParent(string nim);
    void insertParent(NodeMahasiswa* P, bool silent = false);
    void deleteParent(string nim);
    void printParent();

    //Child (Mata Kuliah)
    NodeMataKuliah* createChild(string kodeMK, string namaMK, int sks);
    NodeMataKuliah* findChild(NodeMahasiswa* parent, string kodeMK);
    void insertChild(NodeMahasiswa* parent, NodeMataKuliah* C, bool silent = false);
    void deleteChild(NodeMahasiswa* parent, string kodeMK);
    void printChild(NodeMahasiswa* parent);

    void printAll();
    void cariPesertaMataKuliah(string kodeMK);
    void tampilkanStatistik();
    void initDummyData();
};

#endif
