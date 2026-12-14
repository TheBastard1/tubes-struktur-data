#include <iostream>
#include <string>
#include "MultiLinkedList.h"

using namespace std;

int main() {
    MultiLinkedList MLL;
    MLL.initDummyData();

    int pilihan;
    string nim, nama, jurusan, kodeMK, namaMK;
    int sks;

    do {
        cout << " +============================================+\n";
        cout << " |  SISTEM KRS MAHASISWA (MULTI LINKED LIST)  |\n";
        cout << " +============================================+\n";
        cout << "1. Tambah Mahasiswa \n";
        cout << "2. Hapus Mahasiswa \n";
        cout << "3. Cari Mahasiswa \n";
        cout << "4. Tampilkan Semua Mahasiswa \n";
        cout << "5. Tambah Mata Kuliah ke Mahasiswa \n";
        cout << "6. Hapus Mata Kuliah dari Mahasiswa \n";
        cout << "7. Lihat KRS Mahasiswa \n";
        cout << "8. Tampilkan Seluruh Struktur \n";
        cout << "9. Cari Peserta per Mata Kuliah\n";
        cout << "10.Lihat Statistik Akademik\n";
        cout << "0. Keluar\n";
        cout << "Pilih menu (0-10): ";
        cin >> pilihan;
        cin.ignore();

        switch (pilihan) {
            case 1:
                cout << "Masukkan NIM     : "; getline(cin, nim);
                cout << "Masukkan Nama    : "; getline(cin, nama);
                cout << "Masukkan Jurusan : "; getline(cin, jurusan);
                MLL.insertParent(MLL.createParent(nim, nama, jurusan));
                break;

            case 2:
                cout << "Masukkan NIM yang akan dihapus: "; getline(cin, nim);
                MLL.deleteParent(nim);
                break;

            case 3: {
                cout << "Masukkan NIM yang dicari: "; getline(cin, nim);
                NodeMahasiswa* found = MLL.findParent(nim);
                if (found != nullptr) {
                    cout << "[Ditemukan] " << found->nim << " - " << found->nama
                         << " (" << found->jurusan << ") | Total SKS: " << MLL.hitungTotalSKS(found) << "\n";
                } else {
                    cout << "[Tidak Ditemukan] NIM " << nim << " tidak terdaftar.\n";
                }
                break;
            }

            case 4:
                MLL.printParent();
                break;

            case 5: {
                cout << "Masukkan NIM Mahasiswa : "; getline(cin, nim);
                NodeMahasiswa* parent = MLL.findParent(nim);
                if (parent == nullptr) {
                    cout << "[Gagal] Mahasiswa tidak ditemukan.\n";
                } else {
                    cout << "Masukkan Kode MK       : "; getline(cin, kodeMK);
                    cout << "Masukkan Nama MK       : "; getline(cin, namaMK);
                    cout << "Masukkan Bobot SKS     : "; cin >> sks;
                    cin.ignore();
                    MLL.insertChild(parent, MLL.createChild(kodeMK, namaMK, sks));
                }
                break;
            }

            case 6: {
                cout << "Masukkan NIM Mahasiswa : "; getline(cin, nim);
                NodeMahasiswa* parent = MLL.findParent(nim);
                if (parent == nullptr) {
                    cout << "[Gagal] Mahasiswa tidak ditemukan.\n";
                } else {
                    cout << "Masukkan Kode MK yang dihapus: "; getline(cin, kodeMK);
                    MLL.deleteChild(parent, kodeMK);
                }
                break;
            }

            case 7: {
                cout << "Masukkan NIM Mahasiswa : "; getline(cin, nim);
                MLL.printChild(MLL.findParent(nim));
                break;
            }

            case 8:
                MLL.printAll();
                break;

            case 9:
                cout << "Masukkan Kode MK yang dicari (contoh: RPL201): ";
                getline(cin, kodeMK);
                MLL.cariPesertaMataKuliah(kodeMK);
                break;

            case 10:
                MLL.tampilkanStatistik();
                break;

            case 0:
                cout << "Program selesai. Terima kasih!\n";
                break;

            default:
                cout << "[Error] Pilihan tidak valid!\n";
        }
    } while (pilihan != 0);

    return 0;
}
