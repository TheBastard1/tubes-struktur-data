#ifndef MAHASISWA_H
#define MAHASISWA_H

#include <string>
#include "MataKuliah.h"
using namespace std;

class NodeMahasiswa {
public:
    string nim;
    string nama;
    string jurusan;
    NodeMahasiswa* next;
    NodeMataKuliah* firstChild;

    NodeMahasiswa(string nimMhs, string namaMhs, string jurusanMhs) {
        nim = nimMhs;
        nama = namaMhs;
        jurusan = jurusanMhs;
        next = nullptr;
        firstChild = nullptr;
    }
};

#endif
