
#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <set>
#include <limits>
#include <algorithm>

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
};

map<string, File> files;
set<int> usedBlocks;

// ===============================
// INPUT VALIDATION
// ===============================

static int inputFSAngka(string pesan, int min, int max) {
    int nilai;

    while (true) {
        cout << pesan;

        if (cin >> nilai && nilai >= min && nilai <= max)
            return nilai;

        cout << "Input tidak valid!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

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

    int jumlah = inputFSAngka(
        "Jumlah blok data: ", 1, TOTAL_BLOCKS
    );

    cout << "\nMetode alokasi:\n";
    cout << "1. Contiguous Allocation\n";
    cout << "2. Linked Allocation\n";
    cout << "3. Indexed Allocation\n";

    int metode = inputFSAngka("Pilih metode: ", 1, 3);

    File file;
    file.name = nama;

    if (!allocateFileBlocks(file, jumlah, metode))
        return;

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

    file.content = isi;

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

    cout << "Nama file baru: ";
    cin >> baru;

    if (files.count(baru)) {
        cout << "Nama file baru sudah digunakan!\n";
        return;
    }

    File file = files[lama];
    files.erase(lama);

    file.name = baru;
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

    File salinan;
    salinan.name = tujuan;
    salinan.content = files[sumber].content;
    salinan.canRead = files[sumber].canRead;
    salinan.canWrite = files[sumber].canWrite;

    int jumlah = (int)files[sumber].blocks.size();
    int metode = files[sumber].allocation;

    if (!allocateFileBlocks(salinan, jumlah, metode))
        return;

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

    int jumlahBaru = inputFSAngka(
        "Jumlah blok data setelah truncate: ",
        1,
        (int)file.blocks.size()
    );

    while ((int)file.blocks.size() > jumlahBaru) {
        usedBlocks.erase(file.blocks.back());
        file.blocks.pop_back();
    }

    file.content.clear();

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
             << " | Blok data: " << file.blocks.size()
             << " | Read: " << (file.canRead ? "Ya" : "Tidak")
             << " | Write: " << (file.canWrite ? "Ya" : "Tidak")
             << endl;
    }

    cout << "\nTotal file: " << files.size() << endl;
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

    int baca = inputFSAngka(
        "Izinkan baca? (1=Ya, 0=Tidak): ", 0, 1
    );

    int tulis = inputFSAngka(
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

    int pilih = inputFSAngka("Pilih metode: ", 1, 2);

    if (pilih == 1) {
        cout << "\nSequential Access\n";
        cout << "Blok dibaca secara berurutan:\n";

        for (int i = 0; i < (int)file.blocks.size(); i++) {
            cout << "Data ke-" << i + 1
                 << " berada di blok "
                 << file.blocks[i] << endl;
        }
    }
    else {
        cout << "\nDirect Access\n";

        int posisi = inputFSAngka(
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

    cout << "\nStatus blok:\n";

    for (int i = 0; i < TOTAL_BLOCKS; i++) {
        cout << "Blok " << i << ": "
             << (usedBlocks.count(i) ? "Terpakai" : "Kosong")
             << endl;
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

        pilih = inputFSAngka("Pilih menu: ", 0, 12);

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
            case 10: renameFile(); break;
            case 11: copyFile(); break;
            case 12: truncateFile(); break;
            case 0:
                cout << "Kembali ke Menu Utama...\n";
                break;
        }

    } while (pilih != 0);
}
