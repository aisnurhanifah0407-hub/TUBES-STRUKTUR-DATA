#include "kasir.h"

// 1. ARRAY: Daftar kategori barang
string kategori[JUMLAH_KATEGORI] = {"Makanan", "Minuman", "Kebutuhan"};

// Menampilkan semua kategori dari array
void tampilKategori() {
    cout << "\n--- Daftar Kategori (Array) ---\n";
    for (int i = 0; i < JUMLAH_KATEGORI; i++) {
        cout << i << ". " << kategori[i] << "\n";
    }
}

// 2. SINGLE LINKED LIST: head menunjuk barang pertama
Barang* headBarang = nullptr;

// CREATE: menambah barang di akhir linked list
void tambahBarang(string nama, int idxKategori, int harga) {
    Barang* baru = new Barang{nama, idxKategori, harga, nullptr};
    if (!headBarang) {
        headBarang = baru;
    } else {
        Barang* temp = headBarang;
        while (temp->next) temp = temp->next;
        temp->next = baru;
    }
}

// READ: menelusuri linked list dan menampilkan barang
void tampilBarang() {
    cout << "\n--- Daftar Barang (SLL) ---\n";
    if (!headBarang) {
        cout << "Belum ada barang.\n";
        return;
    }
    Barang* temp = headBarang;
    int no = 1;
    while (temp) {
        cout << no++ << ". " << temp->nama
             << " [" << kategori[temp->idxKategori] << "]"
             << " - Rp" << temp->harga << "\n";
        temp = temp->next;
    }
}

// 3. QUEUE: front = antrian depan, rear = antrian belakang
NodeQueue* frontAntrian = nullptr;
NodeQueue* rearAntrian = nullptr;

// Enqueue: menambah pelanggan ke belakang antrian
void masukAntrian(string nama) {
    NodeQueue* baru = new NodeQueue{nama, nullptr};
    if (!rearAntrian) {
        frontAntrian = rearAntrian = baru;
    } else {
        rearAntrian->next = baru;
        rearAntrian = baru;
    }
}

// Dequeue: mengeluarkan pelanggan terdepan dan mengembalikan namanya
string layaniAntrian() {
    if (!frontAntrian) return "";
    NodeQueue* hapus = frontAntrian;
    string nama = hapus->pelanggan;
    frontAntrian = frontAntrian->next;
    if (!frontAntrian) rearAntrian = nullptr;
    delete hapus;
    return nama;
}

// Menampilkan antrian dari depan ke belakang
void tampilAntrian() {
    cout << "\n--- Antrian Pelanggan (Queue) ---\n";
    if (!frontAntrian) {
        cout << "Antrian kosong.\n";
        return;
    }
    NodeQueue* temp = frontAntrian;
    int no = 1;
    while (temp) {
        cout << no++ << ". " << temp->pelanggan << "\n";
        temp = temp->next;
    }
}

// 4. STACK: top menunjuk transaksi terbaru
Transaksi* topRiwayat = nullptr;

// Push: menyimpan transaksi di puncak stack
void pushTransaksi(string pelanggan, string item, int total) {
    Transaksi* baru = new Transaksi{pelanggan, item, total, topRiwayat};
    topRiwayat = baru;
}

// Pop: menghapus transaksi paling atas (terakhir)
void undoTransaksi() {
    if (!topRiwayat) {
        cout << "Tidak ada transaksi untuk di-undo.\n";
        return;
    }
    Transaksi* hapus = topRiwayat;
    cout << "Undo transaksi: " << hapus->pelanggan
         << " (" << hapus->item << ", Rp" << hapus->total << ")\n";
    // ===== TAMBAHAN BARU: pelanggan kembali ke depan antrian =====
    frontAntrian = new NodeQueue{hapus->pelanggan, frontAntrian};
    if (!rearAntrian) rearAntrian = frontAntrian;
    cout << hapus->pelanggan << " kembali ke depan antrian.\n";
    // ===== AKHIR TAMBAHAN =====
    topRiwayat = topRiwayat->next;
    delete hapus;
}

// Menampilkan riwayat dari transaksi terbaru
void tampilRiwayat() {
    cout << "\n--- Riwayat Transaksi / Top Stack ---\n";
    if (!topRiwayat) {
        cout << "Riwayat kosong.\n";
        return;
    }
    Transaksi* temp = topRiwayat;
    while (temp) {
        cout << "- " << temp->pelanggan << ": " << temp->item
             << " (Rp" << temp->total << ")\n";
        temp = temp->next;
    }
}

// ===== TAMBAHAN: SEARCH, UPDATE, DELETE, STATISTIK =====

// SEARCH: mencari barang berdasarkan nama
Barang* cariBarang(string nama) {
    Barang* temp = headBarang;
    while (temp && temp->nama != nama) temp = temp->next;
    return temp;
}

// UPDATE: mengubah harga barang
void ubahHarga(string nama, int hargaBaru) {
    Barang* b = cariBarang(nama);
    if (!b) {
        cout << "Barang tidak ditemukan.\n";
        return;
    }
    b->harga = hargaBaru;
    cout << "Harga berhasil diubah.\n";
}

// DELETE: menghapus barang dari linked list
void hapusBarang(string nama) {
    Barang* hapus = cariBarang(nama);
    if (!hapus) {
        cout << "Barang tidak ditemukan.\n";
        return;
    }
    if (hapus == headBarang) {
        headBarang = headBarang->next;
    } else {
        Barang* temp = headBarang;
        while (temp->next != hapus) temp = temp->next;
        temp->next = hapus->next;
    }
    delete hapus;
    cout << "Barang berhasil dihapus.\n";
}

// STATISTIK: jumlah, harga termurah/termahal/rata-rata, dan pendapatan
void tampilStatistik() {
    int jumlah = 0, totalHarga = 0, termurah = 0, termahal = 0, pendapatan = 0;
    for (Barang* b = headBarang; b; b = b->next) {
        if (jumlah == 0 || b->harga < termurah) termurah = b->harga;
        if (b->harga > termahal) termahal = b->harga;
        totalHarga += b->harga;
        jumlah++;
    }
    for (Transaksi* t = topRiwayat; t; t = t->next) pendapatan += t->total;

    cout << "\n--- Statistik ---\n";
    cout << "Jumlah barang: " << jumlah << "\n";
    if (jumlah > 0) {
        cout << "Harga termurah: Rp" << termurah << "\n";
        cout << "Harga termahal: Rp" << termahal << "\n";
        cout << "Rata-rata harga: Rp" << totalHarga / jumlah << "\n";
    }
    cout << "Total pendapatan: Rp" << pendapatan << "\n";
}
