#ifndef MATAKULIAH_H
#define MATAKULIAH_H

#include <string>
using namespace std;

class NodeMataKuliah {
public:
    string kodeMK;
    string namaMK;
    int sks;
    NodeMataKuliah* next;

    NodeMataKuliah(string kode, string nama, int bobotSKS) {
        kodeMK = kode;
        namaMK = nama;
        sks = bobotSKS;
        next = nullptr;
    }
};

#endif
