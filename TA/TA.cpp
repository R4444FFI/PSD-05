#include <iostream>
using namespace std;

struct Produk {
    int id;
    Produk* kiri;
    Produk* kanan;
    Produk(int x) : id(x), kiri(nullptr), kanan(nullptr) {}
};

Produk* tambahProduk(Produk* root, int id) {
    if (!root) return new Produk(id);
    if (id < root->id) root->kiri = tambahProduk(root->kiri, id);
    else if (id > root->id) root->kanan = tambahProduk(root->kanan, id);
    return root;
}

void tampilProduk(Produk* root) {
    if (!root) return;
    tampilProduk(root->kiri);
    cout << "Produk ID: " << root->id << endl;
    tampilProduk(root->kanan);
}

Produk* minNode(Produk* root) {
    while (root && root->kiri) root = root->kiri;
    return root;
}

Produk* hapusProduk(Produk* root, int id) {
    if (!root) return nullptr;
    if (id < root->id) root->kiri = hapusProduk(root->kiri, id);
    else if (id > root->id) root->kanan = hapusProduk(root->kanan, id);
    else {
        if (!root->kiri && !root->kanan) {
            delete root;
            return nullptr;
        } else if (!root->kiri) {
            Produk* temp = root->kanan;
            delete root;
            return temp;
        } else if (!root->kanan) {
            Produk* temp = root->kiri;
            delete root;
            return temp;
        } else {
            Produk* penerus = minNode(root->kanan);
            root->id = penerus->id;
            root->kanan = hapusProduk(root->kanan, penerus->id);
        }
    }
    return root;
}

int main() {
    Produk* gudang = nullptr;
    int pilih, id;

    do {
        cout << "\n=== SISTEM MANAJEMEN PRODUK GUDANG ===" << endl;
        cout << "1. Tambah Produk\n2. Hapus Produk\n3. Tampilkan Produk (Urut ID)\n4. Keluar\n";
        cout << "Pilih menu: ";
        cin >> pilih;

        if (pilih == 1) {
            cout << "Masukkan ID produk: ";
            cin >> id;
            gudang = tambahProduk(gudang, id);
            cout << "Produk berhasil ditambahkan.\n";
        } else if (pilih == 2) {
            cout << "Masukkan ID produk yang akan dihapus: ";
            cin >> id;
            gudang = hapusProduk(gudang, id);
            cout << "Produk berhasil dihapus (jika ditemukan).\n";
        } else if (pilih == 3) {
            cout << "\nDaftar Produk (berdasarkan ID):" << endl;
            tampilProduk(gudang);
        }
    } while (pilih != 4);

    cout << "Program selesai. Terima kasih!" << endl;
    return 0;
}