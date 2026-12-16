
#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include "main_memory.h"

using namespace std;

// ===============================
// LOGICAL DAN PHYSICAL ADDRESS
// ===============================

void addressTranslation() {
    int base, limit, logical;

    cout << "\n=== LOGICAL & PHYSICAL ADDRESS ===\n";

    cout << "Masukkan Base Address: ";
    cin >> base;

    cout << "Masukkan Limit (ukuran proses): ";
    cin >> limit;

    cout << "Masukkan Logical Address: ";
    cin >> logical;

    if (base < 0 || limit <= 0 || logical < 0) {
        cout << "Input tidak valid.\n";
        return;
    }

    if (logical >= limit) {
        cout << "\nAddress tidak valid!\n";
        cout << "Terjadi segmentation fault.\n";
    } else {
        int physical = base + logical;

        cout << "\nLogical Address: " << logical << endl;
        cout << "Base Address: " << base << endl;
        cout << "Physical Address: " << physical << endl;
        cout << "Status: Address valid.\n";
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
    cout << "Pilih algoritma: ";
    cin >> pilihan;

    if (pilihan < 1 || pilihan > 3) {
        cout << "Pilihan tidak valid.\n";
        return;
    }

    cout << "Jumlah memory block: ";
    cin >> jumlahBlok;

    if (jumlahBlok <= 0 || jumlahBlok > 50) {
        cout << "Jumlah blok tidak valid.\n";
        return;
    }

    vector<int> blok(jumlahBlok);

    cout << "\nMasukkan ukuran setiap block:\n";
    for (int i = 0; i < jumlahBlok; i++) {
        cout << "Block " << i + 1 << ": ";
        cin >> blok[i];

        if (blok[i] <= 0) {
            cout << "Ukuran harus lebih dari 0.\n";
            return;
        }
    }

    cout << "\nJumlah proses: ";
    cin >> jumlahProses;

    if (jumlahProses <= 0 || jumlahProses > 50) {
        cout << "Jumlah proses tidak valid.\n";
        return;
    }

    vector<int> proses(jumlahProses);

    cout << "\nMasukkan ukuran setiap proses:\n";
    for (int i = 0; i < jumlahProses; i++) {
        cout << "P" << i << ": ";
        cin >> proses[i];

        if (proses[i] <= 0) {
            cout << "Ukuran proses harus lebih dari 0.\n";
            return;
        }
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

            // Sisa ruang menjadi free block baru.
            blok[index] = sisa;

            // Block yang habis tidak dapat digunakan lagi.
            if (blok[index] == 0) {
                blok[index] = -1;
            }
        } else {
            cout << left << setw(12) << ("P" + to_string(i))
                 << setw(15) << proses[i]
                 << setw(15) << "Tidak dialokasikan"
                 << "-" << endl;
        }
    }

    cout << "\nSisa memory block:\n";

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

    if (jumlahHole > 1) {
        cout << "External fragmentation: "
             << totalFree - largestHole << endl;
    } else {
        cout << "External fragmentation: 0\n";
    }
}

// ===============================
// FRAGMENTATION
// ===============================

void fragmentation() {
    int totalFree, largestHole;

    cout << "\n=== FRAGMENTATION ===\n";

    cout << "Masukkan total free memory: ";
    cin >> totalFree;

    cout << "Masukkan ukuran free block terbesar: ";
    cin >> largestHole;

    if (totalFree < 0 || largestHole < 0 ||
        largestHole > totalFree) {
        cout << "Input tidak valid.\n";
        return;
    }

    int external = totalFree - largestHole;

    cout << "\nTotal free memory: " << totalFree << endl;
    cout << "Free block terbesar: " << largestHole << endl;
    cout << "External fragmentation: " << external << endl;

    cout << "\nInternal fragmentation terjadi ketika\n";
    cout << "ruang yang dialokasikan lebih besar dari kebutuhan proses.\n";
}

// ===============================
// COMPACTION
// ===============================

void compaction() {
    int jumlah;

    cout << "\n=== MEMORY COMPACTION ===\n";
    cout << "Jumlah free block: ";
    cin >> jumlah;

    if (jumlah <= 0 || jumlah > 50) {
        cout << "Jumlah block tidak valid.\n";
        return;
    }

    vector<int> holes(jumlah);
    int totalFree = 0;

    cout << "\nMasukkan ukuran setiap free block:\n";

    for (int i = 0; i < jumlah; i++) {
        cout << "Free block " << i + 1 << ": ";
        cin >> holes[i];

        if (holes[i] <= 0) {
            cout << "Ukuran harus lebih dari 0.\n";
            return;
        }

        totalFree += holes[i];
    }

    cout << "\nSebelum compaction:\n";

    for (int i = 0; i < jumlah; i++) {
        cout << holes[i] << " ";
    }

    cout << "\nTotal free memory: " << totalFree << endl;

    cout << "\nSetelah compaction:\n";
    cout << "Free block gabungan: " << totalFree << endl;

    cout << "Compaction menggabungkan ruang kosong\n";
    cout << "menjadi satu area yang berurutan.\n";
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
        cout << "1. Logical & Physical Address\n";
        cout << "2. Memory Allocation\n";
        cout << "3. Fragmentation\n";
        cout << "4. Memory Compaction\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "========================================\n";
        cout << "Pilih menu: ";

        cin >> pilihan;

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

            case 0:
                cout << "Kembali ke Menu Utama...\n";
                break;

            default:
                cout << "Pilihan tidak valid!\n";
        }

    } while (pilihan != 0);
}
