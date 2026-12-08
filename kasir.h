#ifndef KASIR_H
#define KASIR_H

#include <iostream>
#include <string>
using namespace std;

// Konstanta dan struct
const int JUMLAH_KATEGORI = 3;

// 2. SLL (Single Linked List): Daftar barang
struct Barang {
    string nama;
    int idxKategori;
    int harga;
    Barang* next;
};

// 3. QUEUE: Antrian pelanggan
struct NodeQueue {
    string pelanggan;
    NodeQueue* next;
};

// 4. STACK: Undo transaksi
struct Transaksi {
    string pelanggan;
    string item;
    int total;
    Transaksi* next;
};

// Variabel global (dibuat di kasir.cpp)
extern string kategori[JUMLAH_KATEGORI];
extern Barang* headBarang;
extern NodeQueue* frontAntrian;
extern NodeQueue* rearAntrian;
extern Transaksi* topRiwayat;

// Daftar fungsi
void tampilKategori();
void tambahBarang(string nama, int idxKategori, int harga);
void tampilBarang();
void masukAntrian(string nama);
string layaniAntrian();
void tampilAntrian();
void pushTransaksi(string pelanggan, string item, int total);
void undoTransaksi();
void tampilRiwayat();
Barang* cariBarang(string nama);
void ubahHarga(string nama, int hargaBaru);
void hapusBarang(string nama);
void tampilStatistik();

#endif