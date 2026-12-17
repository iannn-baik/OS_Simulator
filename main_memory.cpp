#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <string>
#include <limits>
#include "main_memory.h"

#include "input.h"

using namespace std;

// ===============================
// INPUT VALIDATION
// ===============================


// ===============================
// LOGICAL & PHYSICAL ADDRESS
// ===============================

void addressTranslation() {
    int base, limit, logical;

    cout << "\n=== LOGICAL & PHYSICAL ADDRESS ===\n";

    base = inputAngka("Masukkan Base Address: ");
    limit = inputAngka("Masukkan Limit (ukuran proses): ", 1);
    logical = inputAngka("Masukkan Logical Address: ");

    cout << "\n=== SIMULASI MMU ===\n";
    cout << "MMU memeriksa logical address terhadap limit.\n";

    if (logical >= limit) {
        cout << "\nLogical Address: " << logical << endl;
        cout << "Limit: " << limit << endl;
        cout << "Status: INVALID ADDRESS\n";
        cout << "Terjadi pelanggaran batas memori.\n";
        cout << "MMU menghasilkan trap ke sistem operasi.\n";
    } else {
        int physical = base + logical;

        cout << "\nLogical Address: " << logical << endl;
        cout << "Base Address: " << base << endl;
        cout << "Limit: " << limit << endl;
        cout << "Physical Address: " << physical << endl;

        cout << "\nStatus: VALID ADDRESS\n";
        cout << "Perhitungan: Base + Logical Address\n";
        cout << base << " + " << logical << " = " << physical << endl;
        cout << "MMU berhasil melakukan translasi alamat.\n";
    }
}

// ===============================
// MEMORY ALLOCATION
// ===============================

// Mengalokasikan semua proses dengan satu metode. Mengembalikan jumlah proses yang gagal.
static int alokasi(int metode, vector<int> blok, const vector<int>& proses) {
    const string nama[] = {"", "First Fit", "Best Fit", "Worst Fit"};
    cout << "\n=== " << nama[metode] << " ===\n";
    cout << left << setw(10) << "Proses" << setw(10) << "Ukuran" << setw(22) << "Block" << "Sisa\n";
    vector<int> gagal;

    for (size_t i = 0; i < proses.size(); i++) {
        int index = -1;
        for (size_t j = 0; j < blok.size(); j++) {
            if (blok[j] < proses[i]) continue;
            if (index == -1 ||
                (metode == 2 && blok[j] < blok[index]) ||
                (metode == 3 && blok[j] > blok[index]))
                index = j;
            if (metode == 1) break;
        }
        cout << left << setw(10) << ("P" + to_string(i)) << setw(10) << proses[i];
        if (index == -1) {
            cout << setw(22) << "Tidak dialokasikan" << "-\n";
            gagal.push_back(i);
        } else {
            blok[index] -= proses[i];
            cout << setw(22) << ("Block " + to_string(index + 1)) << blok[index] << endl;
        }
    }

    int total = 0, terbesar = 0;
    cout << "Sisa tiap block: ";
    for (int b : blok) {
        cout << b << " ";
        total += b;
        terbesar = max(terbesar, b);
    }
    cout << "\nTotal ruang kosong: " << total << " | Hole terbesar: " << terbesar << endl;

    bool eksternal = false;
    for (int i : gagal) {
        if (proses[i] <= total) {
            cout << "External fragmentation: P" << i << " (" << proses[i]
                 << ") gagal walau total ruang kosong cukup.\n";
            eksternal = true;
        }
    }
    if (!eksternal) cout << "Tidak terjadi external fragmentation yang menggagalkan alokasi.\n";
    return gagal.size();
}

void memoryAllocation() {
    cout << "\n=== MEMORY ALLOCATION (variable partition) ===\n";
    cout << "1. First Fit\n2. Best Fit\n3. Worst Fit\n4. Bandingkan ketiganya\n";
    int pilihan = inputAngka("Pilih algoritma: ", 1, 4);
    int jumlahBlok = inputAngka("Jumlah memory block: ", 1, 50);
    vector<int> blok = inputVektor("Ukuran block ke-", jumlahBlok, 1);
    int jumlahProses = inputAngka("Jumlah proses: ", 1, 50);
    vector<int> proses = inputVektor("Ukuran P", jumlahProses, 1);

    if (pilihan < 4) {
        alokasi(pilihan, blok, proses);
        return;
    }
    int gagal[4];
    for (int m = 1; m <= 3; m++) gagal[m] = alokasi(m, blok, proses);
    cout << "\n=== RINGKASAN (proses gagal) ===\n";
    cout << "First Fit: " << gagal[1] << " | Best Fit: " << gagal[2]
         << " | Worst Fit: " << gagal[3] << endl;
}

// ===============================
// FRAGMENTATION
// ===============================

void fragmentation() {
    int pilihan;

    cout << "\n=== FRAGMENTATION ===\n";
    cout << "1. Internal Fragmentation\n";
    cout << "2. External Fragmentation\n";

    pilihan = inputAngka("Pilih jenis fragmentasi: ", 1, 2);

    if (pilihan == 1) {
        cout << "\n=== INTERNAL FRAGMENTATION ===\n";

        int ukuranPartisi = inputAngka(
            "Ukuran partisi yang dialokasikan: ", 1
        );

        int ukuranProses = inputAngka(
            "Ukuran proses: ", 1
        );

        if (ukuranProses > ukuranPartisi) {
            cout << "Ukuran proses melebihi ukuran partisi.\n";
            cout << "Alokasi tidak dapat dilakukan.\n";
            return;
        }

        int internal = ukuranPartisi - ukuranProses;

        cout << "\nUkuran partisi: " << ukuranPartisi << endl;
        cout << "Ukuran proses: " << ukuranProses << endl;
        cout << "Internal fragmentation: " << internal << endl;

        cout << "\nInternal fragmentation adalah ruang kosong\n";
        cout << "di dalam partisi yang sudah dialokasikan.\n";
    } else {
        cout << "\n=== EXTERNAL FRAGMENTATION ===\n";
        int jumlah = inputAngka("Jumlah free block: ", 1, 50);
        vector<int> holes = inputVektor("Ukuran free block ke-", jumlah, 1);
        int minta = inputAngka("Ukuran proses yang meminta memori: ", 1);

        int total = 0, terbesar = 0;
        for (int h : holes) {
            total += h;
            terbesar = max(terbesar, h);
        }
        cout << "\nTotal ruang kosong: " << total << "\nHole terbesar: " << terbesar << endl;

        if (minta <= terbesar)
            cout << "Proses dapat dialokasikan.\n";
        else if (minta <= total)
            cout << "EXTERNAL FRAGMENTATION: total cukup, tetapi tidak ada hole yang muat.\n";
        else
            cout << "Memori memang tidak cukup (bukan karena fragmentasi).\n";
    }
}

// ===============================
// MEMORY COMPACTION
// ===============================

static void petaMemori(int total, const vector<int>& mulai, const vector<int>& ukuran) {
    vector<pair<int, int>> urut;
    for (size_t i = 0; i < mulai.size(); i++) urut.push_back({mulai[i], i});
    sort(urut.begin(), urut.end());
    int posisi = 0;
    for (auto [awal, id] : urut) {
        if (awal > posisi) cout << "  [" << posisi << " - " << awal - 1 << "] KOSONG\n";
        cout << "  [" << awal << " - " << awal + ukuran[id] - 1 << "] P" << id << endl;
        posisi = awal + ukuran[id];
    }
    if (posisi < total) cout << "  [" << posisi << " - " << total - 1 << "] KOSONG\n";
}

void compaction() {
    cout << "\n=== MEMORY COMPACTION ===\n";
    int total = inputAngka("Ukuran total memori: ", 1);
    int n = inputAngka("Jumlah proses di memori: ", 1, 20);
    vector<int> mulai(n), ukuran(n);

    for (int i = 0; i < n; i++) {
        while (true) {
            mulai[i] = inputAngka("Alamat awal P" + to_string(i) + ": ", 0, total - 1);
            ukuran[i] = inputAngka("Ukuran P" + to_string(i) + ": ", 1, total);
            bool bentrok = mulai[i] + ukuran[i] > total;
            for (int j = 0; j < i; j++)
                if (mulai[i] < mulai[j] + ukuran[j] && mulai[j] < mulai[i] + ukuran[i])
                    bentrok = true;
            if (!bentrok) break;
            cout << "Melewati batas memori atau bertabrakan dengan proses lain. Ulangi.\n";
        }
    }

    cout << "\nSEBELUM COMPACTION:\n";
    petaMemori(total, mulai, ukuran);

    vector<pair<int, int>> urut;
    for (int i = 0; i < n; i++) urut.push_back({mulai[i], i});
    sort(urut.begin(), urut.end());
    int posisi = 0;
    cout << "\nPemindahan proses:\n";
    for (auto [awal, id] : urut) {
        if (awal != posisi) cout << "  P" << id << ": " << awal << " -> " << posisi << endl;
        mulai[id] = posisi;
        posisi += ukuran[id];
    }

    cout << "\nSETELAH COMPACTION:\n";
    petaMemori(total, mulai, ukuran);
    cout << "Ruang kosong berurutan: " << total - posisi << endl;
}

// ===============================
// SWAPPING
// ===============================

void swapping() {
    int kapasitas, jumlah;

    cout << "\n=== MEMORY SWAPPING ===\n";

    kapasitas = inputAngka(
        "Kapasitas RAM: ", 1
    );

    jumlah = inputAngka(
        "Jumlah proses: ", 1, 20
    );

    vector<int> ukuran(jumlah);
    vector<bool> diRAM(jumlah, false);

    int penggunaanRAM = 0;

    cout << "\nMasukkan ukuran setiap proses:\n";

    for (int i = 0; i < jumlah; i++) {
        ukuran[i] = inputAngka(
            "Ukuran P" + to_string(i) + ": ", 1
        );

        if (penggunaanRAM + ukuran[i] <= kapasitas) {
            diRAM[i] = true;
            penggunaanRAM += ukuran[i];
        }
    }

    cout << "\n=== KONDISI AWAL ===\n";

    for (int i = 0; i < jumlah; i++) {
        cout << "P" << i << ": "
             << (diRAM[i] ? "RAM" : "Disk (Swap)") << endl;
    }

    cout << "Penggunaan RAM: " << penggunaanRAM
         << "/" << kapasitas << endl;

    cout << "\nPilih proses yang akan di-swap out:\n";

    int keluar = inputAngka(
        "Nomor proses: ", 0, jumlah - 1
    );

    if (!diRAM[keluar]) {
        cout << "Proses tersebut sudah berada di disk.\n";
        return;
    }

    diRAM[keluar] = false;
    penggunaanRAM -= ukuran[keluar];

    cout << "\nP" << keluar << " dipindahkan dari RAM ke disk.\n";

    cout << "\nPilih proses yang akan di-swap in:\n";

    int masuk = inputAngka(
        "Nomor proses: ", 0, jumlah - 1
    );

    if (diRAM[masuk]) {
        cout << "Proses tersebut sudah berada di RAM.\n";
        return;
    }

    if (ukuran[masuk] > kapasitas - penggunaanRAM) {
        cout << "RAM tidak memiliki ruang yang cukup.\n";
        cout << "Swap in gagal.\n";
        return;
    }

    diRAM[masuk] = true;
    penggunaanRAM += ukuran[masuk];

    cout << "\nP" << masuk << " berhasil dipindahkan ke RAM.\n";

    cout << "\n=== KONDISI AKHIR ===\n";

    for (int i = 0; i < jumlah; i++) {
        cout << "P" << i << ": "
             << (diRAM[i] ? "RAM" : "Disk (Swap)") << endl;
    }

    cout << "Penggunaan RAM: " << penggunaanRAM
         << "/" << kapasitas << endl;

    cout << "Sisa RAM: " << kapasitas - penggunaanRAM << endl;
}

// ===============================
// MENU MAIN MEMORY
// ===============================

void mainMemoryManagement() {
    int pilihan;

    do {
        cout << "\n========================================\n";
        cout << "       MAIN MEMORY MANAGEMENT\n";
        cout << "========================================\n";
        cout << "1. Logical & Physical Address (MMU)\n";
        cout << "2. Memory Allocation\n";
        cout << "3. Fragmentation\n";
        cout << "4. Memory Compaction\n";
        cout << "5. Memory Swapping\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "========================================\n";

        pilihan = inputAngka("Pilih menu: ", 0, 5);

        switch (pilihan) {
            case 1:
                addressTranslation();
                break;

            case 2:
                memoryAllocation();
                break;

            case 3:
                fragmentation();
                break;

            case 4:
                compaction();
                break;

            case 5:
                swapping();
                break;

            case 0:
                cout << "Kembali ke Menu Utama...\n";
                break;
        }

    } while (pilihan != 0);
}