#include <iostream>
#include "MultiLinkedList.h"

using namespace std;

MultiLinkedList::MultiLinkedList() {
    firstParent = nullptr;
}

MultiLinkedList::~MultiLinkedList() {
    while (firstParent != nullptr) {
        NodeMahasiswa* tempParent = firstParent;
        firstParent = firstParent->next;

        NodeMataKuliah* tempChild = tempParent->firstChild;
        while (tempChild != nullptr) {
            NodeMataKuliah* hapusChild = tempChild;
            tempChild = tempChild->next;
            delete hapusChild;
        }
        delete tempParent;
    }
}

int MultiLinkedList::hitungTotalSKS(NodeMahasiswa* parent) {
    if (parent == nullptr) return 0;
    int total = 0;
    NodeMataKuliah* C = parent->firstChild;
    while (C != nullptr) {
        total += C->sks;
        C = C->next;
    }
    return total;
}

//PARENT (MAHASISWA)

NodeMahasiswa* MultiLinkedList::createParent(string nim, string nama, string jurusan) {
    return new NodeMahasiswa(nim, nama, jurusan);
}

NodeMahasiswa* MultiLinkedList::findParent(string nim) {
    NodeMahasiswa* P = firstParent;
    while (P != nullptr) {
        if (P->nim == nim) {
            return P;
        }
        P = P->next;
    }
    return nullptr;
}

void MultiLinkedList::insertParent(NodeMahasiswa* P, bool silent) {
    if (findParent(P->nim) != nullptr) {
        if (!silent) cout << "[Gagal] NIM " << P->nim << " sudah terdaftar!\n";
        delete P;
        return;
    }

    if (firstParent == nullptr) {
        firstParent = P;
    } else {
        NodeMahasiswa* temp = firstParent;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = P;
    }
    if (!silent) cout << "[Sukses] Mahasiswa " << P->nama << " berhasil ditambahkan.\n";
}

void MultiLinkedList::deleteParent(string nim) {
    if (firstParent == nullptr) {
        cout << "[Gagal] Data mahasiswa masih kosong.\n";
        return;
    }

    NodeMahasiswa* target = firstParent;
    NodeMahasiswa* prev = nullptr;

    while (target != nullptr && target->nim != nim) {
        prev = target;
        target = target->next;
    }

    if (target == nullptr) {
        cout << "[Gagal] Mahasiswa dengan NIM " << nim << " tidak ditemukan.\n";
        return;
    }

    NodeMataKuliah* childTemp = target->firstChild;
    while (childTemp != nullptr) {
        NodeMataKuliah* hapusChild = childTemp;
        childTemp = childTemp->next;
        delete hapusChild;
    }

    if (prev == nullptr) {
        firstParent = target->next;
    } else {
        prev->next = target->next;
    }

    cout << "[Sukses] Mahasiswa " << target->nama << " (" << nim << ") dan seluruh MK-nya dihapus.\n";
    delete target;
}

void MultiLinkedList::printParent() {
    cout << "\n=== DAFTAR MAHASISWA (PARENT LIST) ===\n";
    if (firstParent == nullptr) {
        cout << "(Belum ada data mahasiswa)\n";
        return;
    }
    NodeMahasiswa* P = firstParent;
    int no = 1;
    while (P != nullptr) {
        cout << no++ << ". [" << P->nim << "] " << P->nama
             << " - " << P->jurusan << " (Total: " << hitungTotalSKS(P) << " SKS)\n";
        P = P->next;
    }
}

//CHILD (MATA KULIAH)

NodeMataKuliah* MultiLinkedList::createChild(string kodeMK, string namaMK, int sks) {
    return new NodeMataKuliah(kodeMK, namaMK, sks);
}

NodeMataKuliah* MultiLinkedList::findChild(NodeMahasiswa* parent, string kodeMK) {
    if (parent == nullptr) return nullptr;
    NodeMataKuliah* C = parent->firstChild;
    while (C != nullptr) {
        if (C->kodeMK == kodeMK) {
            return C;
        }
        C = C->next;
    }
    return nullptr;
}

void MultiLinkedList::insertChild(NodeMahasiswa* parent, NodeMataKuliah* C, bool silent) {
    if (parent == nullptr) {
        if (!silent) cout << "[Gagal] Data mahasiswa tidak ditemukan.\n";
        delete C;
        return;
    }

    if (findChild(parent, C->kodeMK) != nullptr) {
        if (!silent) cout << "[Gagal] " << parent->nama << " sudah mengambil MK " << C->kodeMK << ".\n";
        delete C;
        return;
    }

    if (hitungTotalSKS(parent) + C->sks > 24) {
        if (!silent) cout << "[Gagal] Batas maksimal 24 SKS terlampaui untuk " << parent->nama << "!\n";
        delete C;
        return;
    }

    if (parent->firstChild == nullptr) {
        parent->firstChild = C;
    } else {
        NodeMataKuliah* temp = parent->firstChild;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = C;
    }
    if (!silent) cout << "[Sukses] MK " << C->namaMK << " ditambahkan ke KRS " << parent->nama << ".\n";
}

void MultiLinkedList::deleteChild(NodeMahasiswa* parent, string kodeMK) {
    if (parent == nullptr) {
        cout << "[Gagal] Data mahasiswa tidak ditemukan.\n";
        return;
    }
    if (parent->firstChild == nullptr) {
        cout << "[Gagal] " << parent->nama << " belum mengambil mata kuliah apapun.\n";
        return;
    }

    NodeMataKuliah* target = parent->firstChild;
    NodeMataKuliah* prev = nullptr;

    while (target != nullptr && target->kodeMK != kodeMK) {
        prev = target;
        target = target->next;
    }

    if (target == nullptr) {
        cout << "[Gagal] Kode MK " << kodeMK << " tidak ditemukan pada KRS " << parent->nama << ".\n";
        return;
    }

    if (prev == nullptr) {
        parent->firstChild = target->next;
    } else {
        prev->next = target->next;
    }

    cout << "[Sukses] MK " << target->namaMK << " dihapus dari KRS " << parent->nama << ".\n";
    delete target;
}

void MultiLinkedList::printChild(NodeMahasiswa* parent) {
    if (parent == nullptr) {
        cout << "[Gagal] Mahasiswa tidak ditemukan.\n";
        return;
    }
    cout << "\n--- KRS MAHASISWA: " << parent->nama << " (" << parent->nim << ") ---\n";
    NodeMataKuliah* C = parent->firstChild;
    if (C == nullptr) {
        cout << "Belum ada mata kuliah yang diambil.\n";
        return;
    }
    int no = 1;
    while (C != nullptr) {
        cout << no++ << ". [" << C->kodeMK << "] " << C->namaMK << " (" << C->sks << " SKS)\n";
        C = C->next;
    }
    cout << "Total Beban Studi: " << hitungTotalSKS(parent) << " / 24 SKS\n";
}

// Travelsal & Fitur Kreatif

void MultiLinkedList::printAll() {
    cout << "\n==========================================================\n";
    cout << "         STRUKTUR MULTI LINKED LIST (KRS KAMPUS)          \n";
    cout << "==========================================================\n";
    if (firstParent == nullptr) {
        cout << "Data kosong.\n";
        return;
    }

    NodeMahasiswa* P = firstParent;
    while (P != nullptr) {
        cout << "[PARENT] " << P->nim << " | " << P->nama << " (" << P->jurusan << ")\n";
        NodeMataKuliah* C = P->firstChild;
        if (C == nullptr) {
            cout << "   +-> (Tidak mengambil mata kuliah)\n";
        } else {
            while (C != nullptr) {
                cout << "   |-- [CHILD] " << C->kodeMK << " - " << C->namaMK << " (" << C->sks << " SKS)\n";
                C = C->next;
            }
            cout << "   +-> Total SKS: " << hitungTotalSKS(P) << " SKS\n";
        }
        cout << "----------------------------------------------------------\n";
        P = P->next;
    }
}

void MultiLinkedList::cariPesertaMataKuliah(string kodeMK) {
    cout << "\n=== DAFTAR PESERTA MATA KULIAH [" << kodeMK << "] ===\n";
    NodeMahasiswa* P = firstParent;
    int jumlah = 0;
    string namaMK = "";

    while (P != nullptr) {
        NodeMataKuliah* C = findChild(P, kodeMK);
        if (C != nullptr) {
            namaMK = C->namaMK;
            jumlah++;
            cout << jumlah << ". " << P->nim << " - " << P->nama << " (" << P->jurusan << ")\n";
        }
        P = P->next;
    }

    if (jumlah == 0) {
        cout << "Tidak ada mahasiswa yang mengambil kode MK " << kodeMK << ".\n";
    } else {
        cout << "Mata Kuliah : " << namaMK << " | Total Peserta: " << jumlah << " mahasiswa\n";
    }
}

void MultiLinkedList::tampilkanStatistik() {
    cout << "\n=== RINGKASAN STATISTIK AKADEMIK ===\n";
    int totalMhs = 0;
    int totalPengambilanMK = 0;
    NodeMahasiswa* mhsTerajin = nullptr;
    int maxSKS = -1;

    NodeMahasiswa* P = firstParent;
    while (P != nullptr) {
        totalMhs++;
        int sksSaatIni = hitungTotalSKS(P);
        if (sksSaatIni > maxSKS) {
            maxSKS = sksSaatIni;
            mhsTerajin = P;
        }
        NodeMataKuliah* C = P->firstChild;
        while (C != nullptr) {
            totalPengambilanMK++;
            C = C->next;
        }
        P = P->next;
    }

    cout << "Total Mahasiswa Terdaftar   : " << totalMhs << " orang\n";
    cout << "Total Relasi KRS (Child)    : " << totalPengambilanMK << " mata kuliah\n";
    if (mhsTerajin != nullptr) {
        cout << "Beban SKS Tertinggi         : " << mhsTerajin->nama
             << " (" << maxSKS << " SKS)\n";
    }
}

void MultiLinkedList::initDummyData() {
    insertParent(createParent("109092500031", "Abdul Qodir Aljailani", "S1 Rekayasa Perangkat Lunak"), true);
    insertParent(createParent("109092500012", "Hugo Mahadana", "S1 Rekayasa Perangkat Lunak"), true);
    insertParent(createParent("109092500026", "Keiza Milanetto Ajwa Zein", "S1 Rekayasa Perangkat Lunak"), true);
    insertParent(createParent("109092500039", "Febrian Hadi Wibowo", "S1 Rekayasa Perangkat Lunak"), true);
    insertParent(createParent("109092530001", "Muhammad Rizky Sudiana", "S1 Rekayasa Perangkat Lunak"), true);
    insertParent(createParent("109092500021", "Jasmine Salsabila Hanan", "S1 Rekayasa Perangkat Lunak"), true);

    NodeMahasiswa* m1 = findParent("109092500031");
    insertChild(m1, createChild("RPL201", "Struktur Data", 4), true);
    insertChild(m1, createChild("RPL202", "Arsitektur & Desain Perangkat Lunak", 3), true);
    insertChild(m1, createChild("RPL203", "Pemrograman Berorientasi Objek", 4), true);

    NodeMahasiswa* m2 = findParent("109092500012");
    insertChild(m2, createChild("RPL201", "Struktur Data", 4), true);
    insertChild(m2, createChild("RPL204", "Basis Data", 3), true);

    NodeMahasiswa* m3 = findParent("109092500026");
    insertChild(m3, createChild("RPL301", "Matematika Diskrit", 3), true);
    insertChild(m3, createChild("RPL201", "Struktur Data", 4), true);

    NodeMahasiswa* m4 = findParent("109092500039");
    insertChild(m4, createChild("RPL202", "Arsitektur & Desain Perangkat Lunak", 3), true);
    insertChild(m4, createChild ("RPL304", "Proses Perangkat Lunak", 2), true);

    NodeMahasiswa* m5 = findParent("109092530001");
    insertChild(m5, createChild("RPL202", "Algoritma Pemprograman", 3), true);
    insertChild(m5, createChild("RPL201", "Pemodelan Perangkat Lunak", 3), true);

    NodeMahasiswa* m6 = findParent("109092500021");
    insertChild(m6, createChild("RPL202", "Arsitektur & Desain Perangkat Lunak", 3), true);
    insertChild(m6, createChild("RPL302", "Analisis Kompleksitas Algoritma", 2), true);
}
