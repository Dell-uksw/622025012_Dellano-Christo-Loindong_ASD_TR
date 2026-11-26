#include <stdio.h>
#include <stdlib.h>
#include "utils.h"
#include "auth.h"
#include "pet.h"
#include "service.h"
#include "bst.h"
#include "graph.h"

#define F_AKUN "data/akun.txt"
#define F_DATA "data/penitipan.txt"
#define F_ZONA "data/zona.txt"

static void menuUtama(const char *user) {
    int jumlah, kapasitas;
    Hewan *arr = loadHewan(&jumlah, &kapasitas, F_DATA);
    BST *root = NULL;
    for (int i = 0; i < jumlah; i++) root = insertBST(root, arr[i]);

    NodeAksi *qFront = NULL, *qRear = NULL, *sTop = NULL;
    GraphZona graph;
    loadGraph(&graph, F_ZONA);

    int pilih;
    do {
        printf("\n"); printGaris();
        printf("PETSTAY-C | Petugas: %s | Total Titipan: %d\n", user, jumlah);
        printGaris();
        printf("1. Tambah Penitipan\n");
        printf("2. Lihat Data (Tabel / BST Traversal)\n");
        printf("3. Urutkan Data (Bubble & Selection Sort)\n");
        printf("4. Cari Data (Sequential, Binary, & BST)\n");
        printf("5. Hapus / Check-Out Penitipan\n");
        printf("6. Antrean Grooming (Queue)\n");
        printf("7. Riwayat & Undo Transaksi (Stack)\n");
        printf("8. Peta Zona Kandang (Graph BFS & DFS)\n");
        printf("9. Logout\n");
        pilih = bacaAngka("Pilih menu (1-9): ", 1, 9);

        if (pilih == 1) {
            Hewan h;
            h.id = bacaAngka("ID Titip (1-9999): ", 1, 9999);
            bacaTeks("Nama Hewan : ", h.nama, MAX_STR);
            bacaTeks("Jenis Hewan: ", h.jenis, MAX_STR);
            h.hari = bacaAngka("Lama (hari): ", 1, 365);
            h.biaya = bacaAngka("Biaya/hari : ", 10000, 1000000);

            if (tambahHewan(&arr, &jumlah, &kapasitas, h)) {
                root = insertBST(root, h);
                saveHewan(arr, jumlah, F_DATA);
                pushStack(&sTop, 1, h);
                printf("[+] Berhasil ditambahkan.\n");
            } else printf("[!] ID sudah terpakai.\n");

        } else if (pilih == 2) {
            int sub = bacaAngka("1.Tabel | 2.BST In-Order | 3.BST Pre-Order | 4.BST Post-Order: ", 1, 4);
            if (sub == 1) tampilHewan(arr, jumlah);
            else if (!root) printf("[i] BST kosong.\n");
            else traversalBST(root, sub - 1);

        } else if (pilih == 3) {
            if (jumlah == 0) { printf("[i] Data kosong.\n"); continue; }
            int m = bacaAngka("1.Bubble Sort (Hari) | 2.Selection Sort (Biaya): ", 1, 2);
            int a = bacaAngka("1.Ascending | 2.Descending: ", 1, 2);
            if (m == 1) bubbleSortHari(arr, jumlah, a == 1);
            else selectionSortBiaya(arr, jumlah, a == 1);
            saveHewan(arr, jumlah, F_DATA);
            tampilHewan(arr, jumlah);

        } else if (pilih == 4) {
            if (jumlah == 0) { printf("[i] Data kosong.\n"); continue; }
            int m = bacaAngka("1.Sequential (Nama) | 2.Binary (ID) | 3.BST (ID): ", 1, 3);
            if (m == 1) {
                char k[MAX_STR];
                bacaTeks("Kata kunci nama: ", k, MAX_STR);
                sequentialSearch(arr, jumlah, k);
            } else {
                int id = bacaAngka("Masukkan ID: ", 1, 9999);
                if (m == 2) {
                    int idx = binarySearchId(arr, jumlah, id);
                    if (idx != -1) printf("[+] Ketemu: %s (%s) - %d hari\n", arr[idx].nama, arr[idx].jenis, arr[idx].hari);
                    else printf("[i] ID tidak ditemukan.\n");
                } else {
                    BST *f = searchBST(root, id);
                    if (f) printf("[+] Ketemu di BST: %s (%s)\n", f->data.nama, f->data.jenis);
                    else printf("[i] ID tidak ditemukan di BST.\n");
                }
            }

        } else if (pilih == 5) {
            tampilHewan(arr, jumlah);
            if (jumlah == 0) continue;
            int id = bacaAngka("ID yang dihapus: ", 1, 9999);
            Hewan del;
            if (hapusHewan(arr, &jumlah, id, &del)) {
                root = deleteBST(root, id);
                saveHewan(arr, jumlah, F_DATA);
                pushStack(&sTop, 2, del);
                printf("[+] %s berhasil check-out.\n", del.nama);
            } else printf("[!] ID tidak ditemukan.\n");

        } else if (pilih == 6) {
            int sub = bacaAngka("1.Masuk Antrean | 2.Proses Terdepan | 3.Lihat Antrean: ", 1, 3);
            if (sub == 1) {
                int id = bacaAngka("ID Hewan: ", 1, 9999);
                BST *f = searchBST(root, id);
                if (f) { enqueue(&qFront, &qRear, f->data); printf("[+] %s masuk antrean.\n", f->data.nama); }
                else printf("[!] ID belum terdaftar.\n");
            } else if (sub == 2) {
                Hewan h;
                if (dequeue(&qFront, &qRear, &h)) printf("[+] Selesai grooming: %s\n", h.nama);
                else printf("[i] Antrean kosong.\n");
            } else tampilQueue(qFront);

        } else if (pilih == 7) {
            int sub = bacaAngka("1.Lihat Riwayat | 2.Undo Terakhir: ", 1, 2);
            if (sub == 1) tampilStack(sTop);
            else {
                NodeAksi last;
                if (!popStack(&sTop, &last)) printf("[i] Tidak ada aksi untuk di-undo.\n");
                else if (last.tipe == 1) {
                    hapusHewan(arr, &jumlah, last.data.id, NULL);
                    root = deleteBST(root, last.data.id);
                    saveHewan(arr, jumlah, F_DATA);
                    printf("[+] Undo tambah '%s' berhasil.\n", last.data.nama);
                } else {
                    tambahHewan(&arr, &jumlah, &kapasitas, last.data);
                    root = insertBST(root, last.data);
                    saveHewan(arr, jumlah, F_DATA);
                    printf("[+] Undo hapus '%s' berhasil.\n", last.data.nama);
                }
            }

        } else if (pilih == 8) {
            tampilGraph(&graph);
            int sub = bacaAngka("1.BFS | 2.DFS | 3.Tambah Jalur | 0.Kembali: ", 0, 3);
            if (sub == 1 || sub == 2) {
                int awal = bacaAngka("Zona awal (0-4): ", 0, graph.jumlah - 1);
                if (sub == 1) bfsGraph(&graph, awal);
                else dfsGraph(&graph, awal);
            } else if (sub == 3) {
                int u = bacaAngka("Zona 1 (0-4): ", 0, graph.jumlah - 1);
                int v = bacaAngka("Zona 2 (0-4): ", 0, graph.jumlah - 1);
                graph.adj[u][v] = graph.adj[v][u] = 1;
                saveGraph(&graph, F_ZONA);
                printf("[+] Jalur ditambahkan.\n");
            }
        }
    } while (pilih != 9);

    Hewan dummy; NodeAksi dummyAct;
    while (dequeue(&qFront, &qRear, &dummy));
    while (popStack(&sTop, &dummyAct));
    freeBST(root);
    free(arr);
}

int main(void) {
    User *table[HASH_SIZE];
    initHash(table);
    loadAkun(table, F_AKUN);

    int menu;
    do {
        printf("\n"); printGaris();
        printf("          PETSTAY-C (SISTEM PENITIPAN HEWAN)\n");
        printGaris();
        printf("1. Login\n2. Register\n0. Keluar\n");
        menu = bacaAngka("Pilih (0-2): ", 0, 2);

        if (menu == 1) {
            char u[MAX_STR], p[MAX_STR];
            bacaKredensial("Username: ", u, MAX_STR);
            bacaKredensial("Password: ", p, MAX_STR);
            if (loginAkun(table, u, p)) {
                printf("[+] Login berhasil!\n");
                menuUtama(u);
            } else printf("[!] Username atau password salah.\n");
        } else if (menu == 2) {
            char u[MAX_STR], p[MAX_STR];
            bacaKredensial("Username baru: ", u, MAX_STR);
            bacaKredensial("Password baru: ", p, MAX_STR);
            int res = registerAkun(table, u, p, F_AKUN);
            if (res == 1) printf("[+] Akun berhasil dibuat!\n");
            else if (res == 0) printf("[!] Username sudah digunakan.\n");
            else printf("[!] Gagal membuka file. Pastikan folder 'data/' tersedia.\n");
        }
    } while (menu != 0);

    freeHash(table);
    return 0;
}