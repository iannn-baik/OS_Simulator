
#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <set>
#include <limits>
#include <algorithm>
#include <ctime>
#include "input.h"
#include "file_system.h"

using namespace std;

const int TOTAL_BLOCKS = 100;

struct File {
    string name;
    string content;
    bool canRead = true;
    bool canWrite = true;
    int allocation = 1;
    int indexBlock = -1;
    vector<int> blocks;
    int inode = 0;
    int blockSize = 16;          // byte per blok
    time_t dibuat = 0, diubah = 0;
};

static int inodeBerikutnya = 1;

static string waktu(time_t t) {
    char b[32];
    strftime(b, sizeof b, "%d-%m-%Y %H:%M:%S", localtime(&t));
    return b;
}

map<string, File> files;
set<int> usedBlocks;

// ===============================
// INPUT VALIDATION
// ===============================

static string allocationName(int type) {
    if (type == 1) return "Contiguous";
    if (type == 2) return "Linked";
    return "Indexed";
}

// ===============================
// FREE SPACE MANAGEMENT
// ===============================

static int freeBlockCount() {
    return TOTAL_BLOCKS - (int)usedBlocks.size();
}

static vector<int> getFreeBlocks(int jumlah) {
    vector<int> hasil;

    for (int i = 0; i < TOTAL_BLOCKS && (int)hasil.size() < jumlah; i++) {
        if (!usedBlocks.count(i))
            hasil.push_back(i);
    }

    if ((int)hasil.size() != jumlah)
        hasil.clear();

    return hasil;
}

static vector<int> getContiguousBlocks(int jumlah) {
    for (int i = 0; i <= TOTAL_BLOCKS - jumlah; i++) {
        bool kosong = true;

        for (int j = i; j < i + jumlah; j++) {
            if (usedBlocks.count(j)) {
                kosong = false;
                break;
            }
        }

        if (kosong) {
            vector<int> hasil;

            for (int j = i; j < i + jumlah; j++)
                hasil.push_back(j);

            return hasil;
        }
    }

    return {};
}

static void releaseBlocks(const File& file) {
    for (int block : file.blocks)
        usedBlocks.erase(block);

    if (file.indexBlock != -1)
        usedBlocks.erase(file.indexBlock);
}

// ===============================
// ALOKASI BLOK
// ===============================

static bool allocateFileBlocks(File& file, int jumlah, int metode) {
    vector<int> blok;

    if (metode == 1) {
        blok = getContiguousBlocks(jumlah);

        if (blok.empty()) {
            cout << "Tidak ada ruang berurutan yang cukup!\n";
            return false;
        }
    }
    else if (metode == 2) {
        blok = getFreeBlocks(jumlah);

        if (blok.empty()) {
            cout << "Ruang penyimpanan tidak cukup!\n";
            return false;
        }
    }
    else if (metode == 3) {
        if (jumlah + 1 > freeBlockCount()) {
            cout << "Ruang kosong tidak cukup untuk indexed allocation!\n";
            return false;
        }

        vector<int> semuaBlok = getFreeBlocks(jumlah + 1);

        if (semuaBlok.empty()) {
            cout << "Ruang penyimpanan tidak cukup!\n";
            return false;
        }

        file.indexBlock = semuaBlok[0];

        for (int i = 1; i < (int)semuaBlok.size(); i++)
            blok.push_back(semuaBlok[i]);

        usedBlocks.insert(file.indexBlock);
    }

    for (int block : blok)
        usedBlocks.insert(block);

    file.blocks = blok;
    file.allocation = metode;

    return true;
}

// ===============================
// MENAMPILKAN BLOK
// ===============================

static void tampilkanBlok(const File& file) {
    cout << "Metode alokasi: "
         << allocationName(file.allocation) << endl;

    if (file.allocation == 3)
        cout << "Index block: " << file.indexBlock << endl;

    cout << "Blok data: ";

    for (int block : file.blocks)
        cout << block << " ";

    cout << endl;

    if (file.allocation == 2) {
        cout << "Hubungan linked block:\n";

        for (int i = 0; i < (int)file.blocks.size(); i++) {
            cout << file.blocks[i];

            if (i + 1 < (int)file.blocks.size())
                cout << " -> ";
            else
                cout << " -> NULL";
        }

        cout << endl;
    }
}

// ===============================
// CREATE FILE
// ===============================

static void createFile() {
    string nama;

    cout << "\nNama file: ";
    cin >> nama;

    if (files.count(nama)) {
        cout << "File sudah ada!\n";
        return;
    }

    int jumlah = inputAngka(
        "Jumlah blok data: ", 1, TOTAL_BLOCKS
    );

    cout << "\nMetode alokasi:\n";
    cout << "1. Contiguous Allocation\n";
    cout << "2. Linked Allocation\n";
    cout << "3. Indexed Allocation\n";

    int metode = inputAngka("Pilih metode: ", 1, 3);

    File file;
    file.name = nama;
    file.blockSize = inputAngka("Ukuran blok (byte): ", 1, 4096);

    if (!allocateFileBlocks(file, jumlah, metode))
        return;

    file.inode = inodeBerikutnya++;
    file.dibuat = file.diubah = time(nullptr);
    files[nama] = file;

    cout << "\nFile berhasil dibuat!\n";
    cout << "Nama: " << nama << endl;
    cout << "Jumlah blok data: " << file.blocks.size() << endl;

    tampilkanBlok(file);
}

// ===============================
// READ FILE
// ===============================

static void readFile() {
    string nama;

    cout << "\nNama file yang ingin dibaca: ";
    cin >> nama;

    if (!files.count(nama)) {
        cout << "File tidak ditemukan!\n";
        return;
    }

    File& file = files[nama];

    if (!file.canRead) {
        cout << "Akses ditolak! Tidak memiliki izin baca.\n";
        return;
    }

    cout << "\n=== ISI FILE ===\n";

    if (file.content.empty())
        cout << "(File kosong)\n";
    else
        cout << file.content << endl;
}

// ===============================
// WRITE FILE
// ===============================

static void writeFile() {
    string nama, isi;

    cout << "\nNama file yang ingin ditulis: ";
    cin >> nama;

    if (!files.count(nama)) {
        cout << "File tidak ditemukan!\n";
        return;
    }

    File& file = files[nama];

    if (!file.canWrite) {
        cout << "Akses ditolak! Tidak memiliki izin tulis.\n";
        return;
    }

    cout << "Masukkan isi file (satu baris):\n";

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, isi);

    size_t kapasitas = file.blocks.size() * file.blockSize;
    if (isi.size() > kapasitas) {
        cout << "Gagal: isi " << isi.size() << " byte melebihi kapasitas "
             << kapasitas << " byte.\n";
        return;
    }

    file.content = isi;
    file.diubah = time(nullptr);

    cout << "Isi file berhasil diperbarui!\n";
}

// ===============================
// DELETE FILE
// ===============================

static void deleteFile() {
    string nama;

    cout << "\nNama file yang ingin dihapus: ";
    cin >> nama;

    if (!files.count(nama)) {
        cout << "File tidak ditemukan!\n";
        return;
    }

    if (!files[nama].canWrite) {
        cout << "Akses ditolak! Tidak memiliki izin tulis.\n";
        return;
    }

    releaseBlocks(files[nama]);
    files.erase(nama);

    cout << "File berhasil dihapus!\n";
    cout << "Blok penyimpanan dikembalikan ke ruang kosong.\n";
}

// ===============================
// RENAME FILE
// ===============================

static void renameFile() {
    string lama, baru;

    cout << "\nNama file lama: ";
    cin >> lama;

    if (!files.count(lama)) {
        cout << "File tidak ditemukan!\n";
        return;
    }

    if (!files[lama].canWrite) {
        cout << "Akses ditolak! Tidak memiliki izin tulis.\n";
        return;
    }

    cout << "Nama file baru: ";
    cin >> baru;

    if (files.count(baru)) {
        cout << "Nama file baru sudah digunakan!\n";
        return;
    }

    File file = files[lama];
    files.erase(lama);

    file.name = baru;
    file.diubah = time(nullptr);
    files[baru] = file;

    cout << "Nama file berhasil diubah!\n";
}

// ===============================
// COPY FILE
// ===============================

static void copyFile() {
    string sumber, tujuan;

    cout << "\nNama file sumber: ";
    cin >> sumber;

    if (!files.count(sumber)) {
        cout << "File sumber tidak ditemukan!\n";
        return;
    }

    cout << "Nama file salinan: ";
    cin >> tujuan;

    if (files.count(tujuan)) {
        cout << "Nama file tujuan sudah digunakan!\n";
        return;
    }

    if (!files[sumber].canRead) {
        cout << "Akses ditolak! Tidak memiliki izin baca.\n";
        return;
    }

    File salinan;
    salinan.blockSize = files[sumber].blockSize;
    salinan.name = tujuan;
    salinan.content = files[sumber].content;
    salinan.canRead = files[sumber].canRead;
    salinan.canWrite = files[sumber].canWrite;

    int jumlah = (int)files[sumber].blocks.size();
    int metode = files[sumber].allocation;

    if (!allocateFileBlocks(salinan, jumlah, metode))
        return;

    salinan.inode = inodeBerikutnya++;
    salinan.dibuat = salinan.diubah = time(nullptr);
    files[tujuan] = salinan;

    cout << "File berhasil disalin!\n";
    tampilkanBlok(salinan);
}

// ===============================
// TRUNCATE FILE
// ===============================

static void truncateFile() {
    string nama;

    cout << "\nNama file: ";
    cin >> nama;

    if (!files.count(nama)) {
        cout << "File tidak ditemukan!\n";
        return;
    }

    File& file = files[nama];

    if (!file.canWrite) {
        cout << "Akses ditolak! Tidak memiliki izin tulis.\n";
        return;
    }

    int jumlahBaru = inputAngka(
        "Jumlah blok data setelah truncate: ",
        1,
        (int)file.blocks.size()
    );

    while ((int)file.blocks.size() > jumlahBaru) {
        usedBlocks.erase(file.blocks.back());
        file.blocks.pop_back();
    }

    file.content.clear();
    file.diubah = time(nullptr);

    cout << "Truncate berhasil!\n";
    cout << "Jumlah blok sekarang: "
         << file.blocks.size() << endl;

    tampilkanBlok(file);
}

// ===============================
// STRUKTUR DIREKTORI
// ===============================

static void listFiles() {
    cout << "\n=== ROOT DIRECTORY ===\n";

    if (files.empty()) {
        cout << "Direktori masih kosong.\n";
        return;
    }

    for (const auto& item : files) {
        const File& file = item.second;

        cout << "Nama: " << file.name
             << " | Alokasi: " << allocationName(file.allocation)
             << " | Inode: " << file.inode
             << " | Ukuran: " << file.content.size() << " byte"
             << " | Blok data: " << file.blocks.size()
             << " | Read: " << (file.canRead ? "Ya" : "Tidak")
             << " | Write: " << (file.canWrite ? "Ya" : "Tidak")
             << "\n    Dibuat: " << waktu(file.dibuat)
             << " | Diubah: " << waktu(file.diubah) << endl;
    }

    cout << "\nTotal file: " << files.size() << endl;
}

// Ilustrasi struktur direktori secara konseptual memakai file yang ada
static void strukturDirektori() {
    listFiles();
    cout << "\n1. Single-Level\n2. Two-Level\n3. Tree\n4. Acyclic-Graph\n";
    int p = inputAngka("Tampilkan struktur: ", 1, 4);

    vector<string> nama;
    for (auto& f : files) nama.push_back(f.first);

    if (p == 1) {
        cout << "root/\n";
        for (auto& n : nama) cout << "  |- " << n << endl;
    } else if (p == 2) {
        cout << "MFD/\n";
        for (int u = 0; u < 2; u++) {
            cout << "  |- user" << u + 1 << "/\n";
            for (size_t i = u; i < nama.size(); i += 2) cout << "  |    |- " << nama[i] << endl;
        }
    } else if (p == 3) {
        cout << "root/\n  |- home/\n  |    |- dokumen/\n";
        for (auto& n : nama) cout << "  |    |    |- " << n << endl;
        cout << "  |- system/\n";
    } else {
        cout << "root/\n  |- userA/\n  |    |- shared/ ----+\n  |- userB/            |\n"
             << "       |- shared/ ----+--> data bersama:\n";
        for (auto& n : nama) cout << "                             " << n << endl;
        cout << "Satu data bisa diacu dua direktori, tanpa siklus.\n";
    }
}

// ===============================
// FILE PROTECTION
// ===============================

static void fileProtection() {
    string nama;

    cout << "\nNama file: ";
    cin >> nama;

    if (!files.count(nama)) {
        cout << "File tidak ditemukan!\n";
        return;
    }

    int baca = inputAngka(
        "Izinkan baca? (1=Ya, 0=Tidak): ", 0, 1
    );

    int tulis = inputAngka(
        "Izinkan tulis? (1=Ya, 0=Tidak): ", 0, 1
    );

    files[nama].canRead = baca;
    files[nama].canWrite = tulis;

    cout << "Proteksi file berhasil diperbarui!\n";
}

// ===============================
// ACCESS METHOD
// ===============================

static void accessMethod() {
    string nama;

    cout << "\nNama file: ";
    cin >> nama;

    if (!files.count(nama)) {
        cout << "File tidak ditemukan!\n";
        return;
    }

    File& file = files[nama];

    if (!file.canRead) {
        cout << "Akses ditolak! Tidak memiliki izin baca.\n";
        return;
    }

    cout << "\n=== METODE AKSES FILE ===\n";
    cout << "1. Sequential Access\n";
    cout << "2. Direct Access\n";
    cout << "3. Indexed Access\n";

    int pilih = inputAngka("Pilih metode: ", 1, 3);

    if (pilih == 1) {
        cout << "\nSequential Access\n";
        cout << "Blok dibaca secara berurutan:\n";

        for (int i = 0; i < (int)file.blocks.size(); i++) {
            cout << "Data ke-" << i + 1
                 << " berada di blok "
                 << file.blocks[i] << endl;
        }
    }
    else if (pilih == 3) {
        cout << "\nIndexed Access (tabel indeks: kunci record -> blok)\n";
        for (size_t i = 0; i < file.blocks.size(); i++)
            cout << "  R" << i + 1 << " -> blok " << file.blocks[i] << endl;
        int kunci = inputAngka("Cari record nomor: ", 1, file.blocks.size());
        cout << "Lihat indeks, lalu langsung ke blok " << file.blocks[kunci - 1] << endl;
    }
    else {
        cout << "\nDirect Access\n";

        int posisi = inputAngka(
            "Masukkan nomor urutan blok (1 sampai " +
            to_string(file.blocks.size()) + "): ",
            1,
            (int)file.blocks.size()
        );

        cout << "Data ke-" << posisi
             << " berada di blok "
             << file.blocks[posisi - 1] << endl;
    }
}

// ===============================
// FREE SPACE MANAGEMENT
// ===============================

static void freeSpaceManagement() {
    cout << "\n=== FREE SPACE MANAGEMENT ===\n";

    cout << "Total blok: " << TOTAL_BLOCKS << endl;
    cout << "Blok terpakai: " << usedBlocks.size() << endl;
    cout << "Blok kosong: " << freeBlockCount() << endl;

    cout << "\n1. Bit Vector (1 = kosong, 0 = terpakai)\n";
    for (int i = 0; i < TOTAL_BLOCKS; i++) {
        cout << (usedBlocks.count(i) ? 0 : 1);
        if (i % 10 == 9) cout << "  blok " << i - 9 << "-" << i << endl;
    }

    vector<int> kosong = getFreeBlocks(freeBlockCount());

    cout << "\n2. Linked List\n";
    for (int b : kosong) cout << b << " -> ";
    cout << "NULL\n";

    cout << "\n3. Grouping (blok pertama menyimpan alamat 4 blok berikutnya)\n";
    for (size_t i = 0; i < kosong.size(); i += 5) {
        cout << "Blok " << kosong[i] << ":";
        for (size_t j = i + 1; j < i + 5 && j < kosong.size(); j++) cout << " " << kosong[j];
        cout << endl;
    }

    cout << "\n4. Counting (blok awal, jumlah blok berurutan)\n";
    for (size_t i = 0; i < kosong.size();) {
        size_t j = i + 1;
        while (j < kosong.size() && kosong[j] == kosong[j - 1] + 1) j++;
        cout << "(" << kosong[i] << ", " << j - i << ")\n";
        i = j;
    }
}

// ===============================
// ALLOCATION INFORMATION
// ===============================

static void allocationInformation() {
    cout << "\n=== METODE ALOKASI FILE ===\n";

    cout << "\n1. Contiguous Allocation\n";
    cout << "Blok file disimpan secara berurutan.\n";
    cout << "Kelebihan: akses berurutan dan langsung mudah.\n";
    cout << "Kekurangan: dapat mengalami external fragmentation.\n";

    cout << "\n2. Linked Allocation\n";
    cout << "Blok file dapat berada di lokasi berbeda.\n";
    cout << "Setiap blok terhubung dengan blok berikutnya.\n";
    cout << "Kelebihan: tidak membutuhkan blok berurutan.\n";
    cout << "Kekurangan: akses langsung lebih sulit.\n";

    cout << "\n3. Indexed Allocation\n";
    cout << "Menggunakan index block untuk menyimpan daftar blok data.\n";
    cout << "Kelebihan: mendukung akses langsung.\n";
    cout << "Kekurangan: membutuhkan blok tambahan untuk indeks.\n";
}

// ===============================
// MENU FILE SYSTEM
// ===============================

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
        cout << "10. Rename File\n";
        cout << "11. Copy File\n";
        cout << "12. Truncate File\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "========================================\n";

        pilih = inputAngka("Pilih menu: ", 0, 12);

        switch (pilih) {
            case 1: createFile(); break;
            case 2: readFile(); break;
            case 3: writeFile(); break;
            case 4: deleteFile(); break;
            case 5: strukturDirektori(); break;
            case 6: fileProtection(); break;
            case 7: accessMethod(); break;
            case 8: allocationInformation(); break;
            case 9: freeSpaceManagement(); break;
            case 10: renameFile(); break;
            case 11: copyFile(); break;
            case 12: truncateFile(); break;
            case 0:
                cout << "Kembali ke Menu Utama...\n";
                break;
        }

    } while (pilih != 0);
}
