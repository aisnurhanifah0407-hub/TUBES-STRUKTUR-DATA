#include "kasir.h"

// Program utama: menampilkan menu dan memanggil fungsi sesuai pilihan
int main() {
    int pilihan;
    do {
        cout << "\n=== KASIR MINIMARKET ===\n";
        cout << "1. Lihat Kategori (Array)\n";
        cout << "2. Tambah Barang (SLL)\n";
        cout << "3. Lihat Daftar Barang (SLL)\n";
        cout << "4. Masuk Antrian Pelanggan (Queue)\n";
        cout << "5. Lihat Antrian Pelanggan (Queue)\n";
        cout << "6. Layani Pelanggan & Catat Transaksi (Queue -> Stack)\n";
        cout << "7. Lihat Riwayat Transaksi (Stack)\n";
        cout << "8. Undo Transaksi Terakhir (Stack)\n";
        cout << "9. Cari Barang (SLL)\n";
        cout << "10. Ubah Harga Barang (SLL)\n";
        cout << "11. Hapus Barang (SLL)\n";
        cout << "12. Statistik (SLL & Stack)\n";
        cout << "0. Keluar\n";
        cout << "Pilih menu: ";
        cin >> pilihan;
        cin.ignore();

        if (pilihan == 1) {
            tampilKategori();
        } else if (pilihan == 2) {
            // Tambah barang baru
            string nama;
            int idx, harga;
            tampilKategori();
            cout << "Nama barang: ";
            getline(cin, nama);
            cout << "Pilih indeks kategori (0-" << JUMLAH_KATEGORI - 1 << "): ";
            cin >> idx;
            cout << "Harga: ";
            cin >> harga;
            if (idx >= 0 && idx < JUMLAH_KATEGORI) {
                tambahBarang(nama, idx, harga);
                cout << "Barang berhasil ditambahkan.\n";
            } else {
                cout << "Indeks kategori tidak valid.\n";
            }
        } else if (pilihan == 3) {
            tampilBarang();
        } else if (pilihan == 4) {
            // Pelanggan masuk antrian
            string nama;
            cout << "Nama pelanggan: ";
            getline(cin, nama);
            masukAntrian(nama);
            cout << nama << " masuk antrian.\n";
        } else if (pilihan == 5) {
            tampilAntrian();
        } else if (pilihan == 6) {
            // Layani pelanggan terdepan, hitung total, simpan transaksi
            // Lihat pelanggan terdepan tanpa mengeluarkannya dulu
            string dilayani = frontAntrian ? frontAntrian->pelanggan : "";
            if (dilayani.empty()) {
                cout << "Tidak ada pelanggan dalam antrian.\n";
            } else {
                string item;
                cout << "Melayani pelanggan: " << dilayani << "\n";
                cout << "Detail barang dibeli: ";
                getline(cin, item);
                Barang* b = cariBarang(item);
                if (b) {
                    int jumlah;
                    cout << "Jumlah: ";
                    cin >> jumlah;
                    if (cin && jumlah > 0) {
                        int total = b->harga * jumlah;
                        cout << "Total bayar: Rp" << total << "\n";
                        pushTransaksi(dilayani, item, total);
                        layaniAntrian(); // dequeue setelah transaksi berhasil
                        cout << "Transaksi tersimpan ke Stack.\n";
                    } else {
                        cin.clear();
                        cin.ignore(1000, '\n');
                        cout << "Jumlah tidak valid, transaksi dibatalkan.\n";
                    }
                } else {
                    // Barang tidak ada: tidak dicatat, pelanggan tetap antre
                    cout << "Barang tidak ditemukan, transaksi dibatalkan.\n";
                }
            }
        } else if (pilihan == 7) {
            tampilRiwayat();
        } else if (pilihan == 8) {
            undoTransaksi();
        } else if (pilihan == 9) {
            // Cari barang berdasarkan nama
            string nama;
            cout << "Nama barang: ";
            getline(cin, nama);
            Barang* b = cariBarang(nama);
            if (b) {
                cout << b->nama << " [" << kategori[b->idxKategori] << "] - Rp" << b->harga << "\n";
            } else {
                cout << "Barang tidak ditemukan.\n";
            }
        } else if (pilihan == 10) {
            // Ubah harga barang
            string nama;
            int harga;
            cout << "Nama barang: ";
            getline(cin, nama);
            cout << "Harga baru: ";
            cin >> harga;
            ubahHarga(nama, harga);
        } else if (pilihan == 11) {
            // Hapus barang
            string nama;
            cout << "Nama barang: ";
            getline(cin, nama);
            hapusBarang(nama);
        } else if (pilihan == 12) {
            tampilStatistik();
        }
    } while (pilihan != 0);

    return 0;
}
