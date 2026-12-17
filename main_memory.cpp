#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <string>
#include <limits>
#include "main_memory.h"

using namespace std;

// ===============================
// INPUT VALIDATION
// ===============================

static int inputAngka(string pesan, int minimum = 0, int maksimum = 1000000) {
    int nilai;

    while (true) {
        cout << pesan;

        if (cin >> nilai && nilai >= minimum && nilai <= maksimum) {
            return nilai;
        }

        cout << "Input tidak valid! Masukkan angka "
             << minimum << " sampai " << maksimum << ".\n";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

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

void memoryAllocation() {
    int jumlahBlok, jumlahProses, pilihan;

    cout << "\n=== MEMORY ALLOCATION ===\n";
    cout << "1. First Fit\n";
    cout << "2. Best Fit\n";
    cout << "3. Worst Fit\n";

    pilihan = inputAngka("Pilih algoritma: ", 1, 3);

    jumlahBlok = inputAngka("Jumlah memory block: ", 1, 50);

    vector<int> blok(jumlahBlok);

    cout << "\nMasukkan ukuran setiap block:\n";

    for (int i = 0; i < jumlahBlok; i++) {
        blok[i] = inputAngka(
            "Block " + to_string(i + 1) + ": ", 1
        );
    }

    jumlahProses = inputAngka("\nJumlah proses: ", 1, 50);

    vector<int> proses(jumlahProses);

    cout << "\nMasukkan ukuran setiap proses:\n";

    for (int i = 0; i < jumlahProses; i++) {
        proses[i] = inputAngka(
            "P" + to_string(i) + ": ", 1
        );
    }

    cout << "\n=== HASIL ALOKASI ===\n";

    if (pilihan == 1)
        cout << "Algoritma: First Fit\n";
    else if (pilihan == 2)
        cout << "Algoritma: Best Fit\n";
    else
        cout << "Algoritma: Worst Fit\n";

    cout << "\n";
    cout << left << setw(12) << "Proses"
         << setw(15) << "Ukuran"
         << setw(15) << "Block"
         << "Sisa Block\n";

    for (int i = 0; i < jumlahProses; i++) {
        int index = -1;

        for (int j = 0; j < jumlahBlok; j++) {
            if (blok[j] >= proses[i]) {
                if (pilihan == 1) {
                    index = j;
                    break;
                }

                if (index == -1) {
                    index = j;
                } else if (pilihan == 2 && blok[j] < blok[index]) {
                    index = j;
                } else if (pilihan == 3 && blok[j] > blok[index]) {
                    index = j;
                }
            }
        }

        if (index != -1) {
            int sisa = blok[index] - proses[i];

            cout << left << setw(12) << ("P" + to_string(i))
                 << setw(15) << proses[i]
                 << setw(15) << ("Block " + to_string(index + 1))
                 << sisa << endl;

            blok[index] = sisa;
        } else {
            cout << left << setw(12) << ("P" + to_string(i))
                 << setw(15) << proses[i]
                 << setw(15) << "Tidak dialokasikan"
                 << "-" << endl;
        }
    }

    cout << "\n=== KONDISI MEMORI ===\n";

    int totalFree = 0;
    int largestHole = 0;
    int jumlahHole = 0;

    for (int i = 0; i < jumlahBlok; i++) {
        if (blok[i] > 0) {
            cout << "Block " << i + 1 << ": "
                 << blok[i] << endl;

            totalFree += blok[i];
            largestHole = max(largestHole, blok[i]);
            jumlahHole++;
        }
    }

    cout << "\nTotal free memory: " << totalFree << endl;
    cout << "Jumlah free block: " << jumlahHole << endl;

    int external = totalFree - largestHole;

    cout << "External fragmentation: " << external << endl;

    if (jumlahHole > 1) {
        cout << "Memori memiliki beberapa ruang kosong terpisah.\n";
    } else {
        cout << "Tidak terdapat fragmentasi eksternal berdasarkan simulasi ini.\n";
    }

    cout << "\nCatatan: Simulasi menggunakan variable partition.\n";
    cout << "Sisa block dapat digunakan kembali oleh proses berikutnya.\n";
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

        vector<int> holes(jumlah);

        int totalFree = 0;
        int largestHole = 0;

        for (int i = 0; i < jumlah; i++) {
            holes[i] = inputAngka(
                "Ukuran free block " + to_string(i + 1) + ": ", 1
            );

            totalFree += holes[i];
            largestHole = max(largestHole, holes[i]);
        }

        int external = totalFree - largestHole;

        cout << "\nTotal free memory: " << totalFree << endl;
        cout << "Free block terbesar: " << largestHole << endl;
        cout << "External fragmentation: " << external << endl;

        cout << "\nExternal fragmentation adalah ruang kosong\n";
        cout << "yang tersebar dalam beberapa bagian memori.\n";
    }
}

// ===============================
// MEMORY COMPACTION
// ===============================

void compaction() {
    int jumlah;

    cout << "\n=== MEMORY COMPACTION ===\n";

    jumlah = inputAngka("Jumlah free block: ", 1, 50);

    vector<int> holes(jumlah);

    int totalFree = 0;
    int largestHole = 0;

    cout << "\nMasukkan ukuran setiap free block:\n";

    for (int i = 0; i < jumlah; i++) {
        holes[i] = inputAngka(
            "Free block " + to_string(i + 1) + ": ", 1
        );

        totalFree += holes[i];
        largestHole = max(largestHole, holes[i]);
    }

    cout << "\n=== SEBELUM COMPACTION ===\n";

    for (int i = 0; i < jumlah; i++) {
        cout << "Free block " << i + 1
             << ": " << holes[i] << endl;
    }

    cout << "Total free memory: " << totalFree << endl;
    cout << "Free block terbesar: " << largestHole << endl;

    cout << "\n=== SETELAH COMPACTION ===\n";

    cout << "Free block gabungan: " << totalFree << endl;
    cout << "Jumlah free block: 1\n";
    cout << "External fragmentation: 0\n";

    cout << "\nCompaction menggabungkan ruang kosong\n";
    cout << "menjadi satu area memori yang berurutan.\n";

    cout << "Catatan: Simulasi ini menghitung hasil penggabungan,\n";
    cout << "bukan memindahkan data proses sungguhan.\n";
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