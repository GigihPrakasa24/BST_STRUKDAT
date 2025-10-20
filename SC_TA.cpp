#include <iostream>
#include <string>
using namespace std;

struct Node {
    int kodeBarang;         // Kode unik tiap barang
    string namaBarang;      // Nama barang
    Node *left, *right;

    Node(int kode, string nama) {
        kodeBarang = kode;
        namaBarang = nama;
        left = right = nullptr;
    }
};

// Tambah data barang
Node* insertNode(Node* root, int kode, string nama) {
    if (!root)
        return new Node(kode, nama);
    if (kode < root->kodeBarang)
        root->left = insertNode(root->left, kode, nama);
    else if (kode > root->kodeBarang)
        root->right = insertNode(root->right, kode, nama);
    return root;
}

// Cari barang berdasarkan kode
bool searchNode(Node* root, int kode) {
    if (!root)
        return false;
    if (root->kodeBarang == kode)
        return true;
    if (kode < root->kodeBarang)
        return searchNode(root->left, kode);
    return searchNode(root->right, kode);
}

// Tampilkan data barang (urut berdasarkan kode)
void inorder(Node* root) {
    if (!root)
        return;
    inorder(root->left);
    cout << "Kode: " << root->kodeBarang << " | Nama: " << root->namaBarang << endl;
    inorder(root->right);
}

// Cari kode barang terkecil
int findMin(Node* root) {
    if (!root)
        return -1;
    while (root->left)
        root = root->left;
    return root->kodeBarang;
}

// Cari kode barang terbesar
int findMax(Node* root) {
    if (!root)
        return -1;
    while (root->right)
        root = root->right;
    return root->kodeBarang;
}

// Hitung jumlah barang
int countNodes(Node* root) {
    if (!root)
        return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}

int main() {
    Node* root = nullptr;
    int pilih, kode;
    string nama;

    do {
        cout << "\n=== SISTEM DATA BARANG (BST) ===\n";
        cout << "1. Tambah Barang\n2. Cari Barang\n3. Tampilkan Semua Barang\n";
        cout << "4. Kode Barang Terkecil\n5. Kode Barang Terbesar\n6. Jumlah Barang\n7. Keluar\n";
        cout << "Pilih: ";
        cin >> pilih;

        if (pilih == 1) {
            cout << "Masukkan kode barang: ";
            cin >> kode;
            cin.ignore();
            cout << "Masukkan nama barang: ";
            getline(cin, nama);
            root = insertNode(root, kode, nama);
        } 
        else if (pilih == 2) {
            cout << "Cari kode barang: ";
            cin >> kode;
            cout << (searchNode(root, kode) ? "Barang ditemukan!\n" : "Barang tidak ditemukan.\n");
        } 
        else if (pilih == 3) {
            cout << "\nData Barang (urut berdasarkan kode):\n";
            inorder(root);
        } 
        else if (pilih == 4) {
            cout << "Kode barang terkecil: " << findMin(root) << endl;
        } 
        else if (pilih == 5) {
            cout << "Kode barang terbesar: " << findMax(root) << endl;
        } 
        else if (pilih == 6) {
            cout << "Total barang: " << countNodes(root) << endl;
        }

    } while (pilih != 7);

    return 0;
}
