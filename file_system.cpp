#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <set>
#include <sstream>
using namespace std;

const int TOTAL_BLOCKS = 100;

struct File {
    string name;
    string content;
    bool canRead = true;
    bool canWrite = true;
    int allocation = 1;
    int startBlock = -1;
    vector<int> blocks;
};

map<string, File> files;
set<int> usedBlocks;

string allocationName(int type) {
    if (type == 1) return "Contiguous";
    if (type == 2) return "Linked";
    return "Indexed";
}

int freeBlockCount() {
    return TOTAL_BLOCKS - (int)usedBlocks.size();
}

vector<int> getFreeBlocks(int jumlah) {
    vector<int> hasil;

    for (int i = 0; i < TOTAL_BLOCKS && (int)hasil.size() < jumlah; i++) {
        if (!usedBlocks.count(i))
            hasil.push_back(i);
    }

    if ((int)hasil.size() != jumlah)
        hasil.clear();

    return hasil;
}

void releaseBlocks(const File& file) {
    for (int block : file.blocks)
        usedBlocks.erase(block);
}

void tampilkanBlok(const File& file) {
    cout << "Blok yang digunakan: ";

    for (int block : file.blocks)
        cout << block << " ";

    cout << endl;
}

void createFile() {
    string nama;
    int jumlah, metode;

    cout << "\nNama file: ";
    cin >> nama;

    if (files.count(nama)) {
        cout << "File sudah ada!\n";
        return;
    }

    cout << "Jumlah blok yang dibutuhkan: ";
    cin >> jumlah;

    if (jumlah <= 0 || jumlah > TOTAL_BLOCKS) {
        cout << "Jumlah blok tidak valid!\n";
        return;
    }

    cout << "\nMetode alokasi:\n";
    cout << "1. Contiguous Allocation\n";
    cout << "2. Linked Allocation\n";
    cout << "3. Indexed Allocation\n";
    cout << "Pilih metode: ";
    cin >> metode;

    if (metode < 1 || metode > 3) {
        cout << "Metode tidak valid!\n";
        return;
    }

    vector<int> blok;

    if (metode == 1) {
        bool ditemukan = false;

        for (int i = 0; i <= TOTAL_BLOCKS - jumlah; i++) {
            bool kosong = true;

            for (int j = i; j < i + jumlah; j++) {
                if (usedBlocks.count(j)) {
                    kosong = false;
                    break;
                }
            }

            if (kosong) {
                for (int j = i; j < i + jumlah; j++)
                    blok.push_back(j);

                ditemukan = true;
                break;
            }
        }

        if (!ditemukan) {
            cout << "Tidak ada ruang berurutan yang cukup!\n";
            return;
        }
    } else {
        if (metode == 3 && jumlah + 1 > freeBlockCount()) {
            cout << "Ruang kosong tidak cukup untuk indexed allocation!\n";
            return;
        }

        int kebutuhan = jumlah;

        if (metode == 3)
            kebutuhan++;

        blok = getFreeBlocks(kebutuhan);

        if (blok.empty()) {
            cout << "Ruang penyimpanan tidak cukup!\n";
            return;
        }
    }

    for (int block : blok)
        usedBlocks.insert(block);

    File file;
    file.name = nama;
    file.allocation = metode;
    file.blocks = blok;

    if (metode == 3) {
        file.startBlock = blok[0];
        cout << "\nIndex block: " << file.startBlock << endl;
    } else {
        file.startBlock = blok[0];
    }

    files[nama] = file;

    cout << "\nFile berhasil dibuat!\n";
    cout << "Nama: " << nama << endl;
    cout << "Metode alokasi: " << allocationName(metode) << endl;
    tampilkanBlok(file);
}

void readFile() {
    string nama;

    cout << "\nNama file yang ingin dibaca: ";
    cin >> nama;

    if (!files.count(nama)) {
        cout << "File tidak ditemukan!\n";
        return;
    }

    File& file = files[nama];

    if (!file.canRead) {
        cout << "Akses ditolak! File tidak memiliki izin baca.\n";
        return;
    }

    cout << "\n=== ISI FILE ===\n";
    cout << (file.content.empty() ? "(File kosong)" : file.content) << endl;
}

void writeFile() {
    string nama;
    string isi;

    cout << "\nNama file yang ingin ditulis: ";
    cin >> nama;

    if (!files.count(nama)) {
        cout << "File tidak ditemukan!\n";
        return;
    }

    File& file = files[nama];

    if (!file.canWrite) {
        cout << "Akses ditolak! File tidak memiliki izin tulis.\n";
        return;
    }

    cout << "Masukkan isi file (gunakan satu baris):\n";
    cin.ignore();
    getline(cin, isi);

    file.content = isi;

    cout << "Isi file berhasil diperbarui!\n";
}

void deleteFile() {
    string nama;

    cout << "\nNama file yang ingin dihapus: ";
    cin >> nama;

    if (!files.count(nama)) {
        cout << "File tidak ditemukan!\n";
        return;
    }

    releaseBlocks(files[nama]);
    files.erase(nama);

    cout << "File berhasil dihapus dan blok dikembalikan ke ruang kosong!\n";
}

void listFiles() {
    cout << "\n=== DAFTAR FILE (ROOT DIRECTORY) ===\n";

    if (files.empty()) {
        cout << "Direktori masih kosong.\n";
        return;
    }

    for (const auto& item : files) {
        const File& file = item.second;

        cout << "Nama: " << file.name
             << " | Alokasi: " << allocationName(file.allocation)
             << " | Jumlah blok: " << file.blocks.size()
             << " | Read: " << (file.canRead ? "Ya" : "Tidak")
             << " | Write: " << (file.canWrite ? "Ya" : "Tidak")
             << endl;
    }
}

void fileProtection() {
    string nama;
    int baca, tulis;

    cout << "\nNama file: ";
    cin >> nama;

    if (!files.count(nama)) {
        cout << "File tidak ditemukan!\n";
        return;
    }

    cout << "Izinkan baca? (1=Ya, 0=Tidak): ";
    cin >> baca;

    cout << "Izinkan tulis? (1=Ya, 0=Tidak): ";
    cin >> tulis;

    if ((baca != 0 && baca != 1) ||
        (tulis != 0 && tulis != 1)) {
        cout << "Pilihan izin tidak valid!\n";
        return;
    }

    files[nama].canRead = baca;
    files[nama].canWrite = tulis;

    cout << "Proteksi file berhasil diperbarui!\n";
}

void accessMethod() {
    int pilih;

    cout << "\n=== METODE AKSES FILE ===\n";
    cout << "1. Sequential Access\n";
    cout << "2. Direct Access\n";
    cout << "Pilih metode: ";
    cin >> pilih;

    if (pilih == 1) {
        cout << "\nSequential Access:\n";
        cout << "Data dibaca secara berurutan dari awal hingga akhir.\n";
    } else if (pilih == 2) {
        cout << "\nDirect Access:\n";
        cout << "Data dapat diakses langsung berdasarkan posisi blok.\n";
    } else {
        cout << "Pilihan tidak valid!\n";
    }
}

void freeSpaceManagement() {
    cout << "\n=== FREE SPACE MANAGEMENT ===\n";
    cout << "Total blok: " << TOTAL_BLOCKS << endl;
    cout << "Blok terpakai: " << usedBlocks.size() << endl;
    cout << "Blok kosong: " << freeBlockCount() << endl;

    cout << "\nStatus blok:\n";

    for (int i = 0; i < TOTAL_BLOCKS; i++) {
        cout << i << ": "
             << (usedBlocks.count(i) ? "Terpakai" : "Kosong")
             << endl;
    }
}

void allocationInformation() {
    cout << "\n=== METODE ALOKASI FILE ===\n";

    cout << "\n1. Contiguous Allocation\n";
    cout << "File disimpan pada blok yang berurutan.\n";

    cout << "\n2. Linked Allocation\n";
    cout << "Blok file dapat tersebar dan saling terhubung.\n";

    cout << "\n3. Indexed Allocation\n";
    cout << "Menggunakan satu blok indeks untuk menyimpan daftar blok file.\n";
}

void fileSystemManagement() {
    int pilih;

    do {
        cout << "\n========================================\n";
        cout << "       FILE SYSTEM MANAGEMENT\n";
        cout << "========================================\n";
        cout << "1. Create File\n";
        cout << "2. Read File\n";
        cout << "3. Write File\n";
        cout << "4. Delete File\n";
        cout << "5. Struktur Direktori\n";
        cout << "6. Proteksi File\n";
        cout << "7. Metode Akses File\n";
        cout << "8. Metode Alokasi File\n";
        cout << "9. Free Space Management\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "========================================\n";
        cout << "Pilih menu: ";
        cin >> pilih;

        switch (pilih) {
            case 1: createFile(); break;
            case 2: readFile(); break;
            case 3: writeFile(); break;
            case 4: deleteFile(); break;
            case 5: listFiles(); break;
            case 6: fileProtection(); break;
            case 7: accessMethod(); break;
            case 8: allocationInformation(); break;
            case 9: freeSpaceManagement(); break;
            case 0: break;
            default: cout << "Pilihan tidak valid!\n";
        }

    } while (pilih != 0);
}