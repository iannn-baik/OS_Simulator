#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <string>
#include <limits>
#include "virtual_memory.h"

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

        cout << "Input tidak valid!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// ===============================
// PAGING
// ===============================

void paging() {
    cout << "\n=== PAGING ===\n";

    int pageSize = inputAngka("Ukuran page: ", 1);
    int jumlahPage = inputAngka("Jumlah page: ", 1, 100);

    vector<int> pageTable(jumlahPage);

    cout << "\nMasukkan nomor frame untuk setiap page.\n";
    cout << "Masukkan -1 jika page belum berada di memori.\n";

    for (int i = 0; i < jumlahPage; i++) {
        while (true) {
            cout << "Page " << i << " -> Frame: ";

            if (cin >> pageTable[i] && pageTable[i] >= -1) {
                break;
            }

            cout << "Nomor frame tidak valid.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    cout << "\n=== PAGE TABLE ===\n";
    cout << left << setw(15) << "Page"
         << "Frame\n";

    for (int i = 0; i < jumlahPage; i++) {
        cout << left << setw(15) << i;

        if (pageTable[i] == -1)
            cout << "Tidak tersedia\n";
        else
            cout << pageTable[i] << endl;
    }

    int logicalAddress = inputAngka(
        "\nMasukkan logical address: "
    );

    int pageNumber = logicalAddress / pageSize;
    int offset = logicalAddress % pageSize;

    cout << "\n=== ADDRESS TRANSLATION ===\n";
    cout << "Logical Address: " << logicalAddress << endl;
    cout << "Page Number: " << pageNumber << endl;
    cout << "Offset: " << offset << endl;

    if (pageNumber >= jumlahPage) {
        cout << "Status: INVALID ADDRESS\n";
        cout << "Page berada di luar batas proses.\n";
        return;
    }

    if (pageTable[pageNumber] == -1) {
        cout << "Status: PAGE FAULT\n";
        cout << "Page belum berada di memori utama.\n";
        return;
    }

    int physicalAddress =
        pageTable[pageNumber] * pageSize + offset;

    cout << "Frame Number: " << pageTable[pageNumber] << endl;
    cout << "Physical Address: " << physicalAddress << endl;
    cout << "Status: TRANSLASI BERHASIL\n";
}

// ===============================
// SEGMENTATION
// ===============================

void segmentation() {
    cout << "\n=== SEGMENTATION ===\n";

    int jumlahSegment = inputAngka(
        "Jumlah segment: ", 1, 50
    );

    vector<int> base(jumlahSegment);
    vector<int> limit(jumlahSegment);

    cout << "\nMasukkan informasi setiap segment:\n";

    for (int i = 0; i < jumlahSegment; i++) {
        cout << "\nSegment " << i << endl;

        base[i] = inputAngka("Base address: ");
        limit[i] = inputAngka("Limit: ", 1);
    }

    int segment = inputAngka(
        "\nNomor segment yang diakses: ", 0, jumlahSegment - 1
    );

    int offset = inputAngka("Masukkan offset: ");

    cout << "\n=== HASIL SEGMENTATION ===\n";

    cout << "Segment: " << segment << endl;
    cout << "Base: " << base[segment] << endl;
    cout << "Limit: " << limit[segment] << endl;
    cout << "Offset: " << offset << endl;

    if (offset >= limit[segment]) {
        cout << "\nSTATUS: SEGMENTATION FAULT\n";
        cout << "Offset melewati batas segment.\n";
    } else {
        int physicalAddress = base[segment] + offset;

        cout << "\nPhysical Address: "
             << physicalAddress << endl;

        cout << "Status: ADDRESS VALID\n";
    }
}

// ===============================
// DEMAND PAGING
// ===============================

void demandPaging() {
    cout << "\n=== DEMAND PAGING ===\n";

    int jumlahFrame = inputAngka(
        "Jumlah frame: ", 1, 20
    );

    int jumlahReferensi = inputAngka(
        "Jumlah referensi page: ", 1, 100
    );

    vector<int> pages(jumlahReferensi);

    cout << "\nMasukkan reference string:\n";

    for (int i = 0; i < jumlahReferensi; i++) {
        pages[i] = inputAngka(
            "Page ke-" + to_string(i + 1) + ": "
        );
    }

    vector<int> frames;
    int nextVictim = 0;
    int pageFault = 0;
    int pageHit = 0;

    cout << "\n=== PROSES DEMAND PAGING ===\n";

    for (int page : pages) {
        auto it = find(frames.begin(), frames.end(), page);

        if (it != frames.end()) {
            pageHit++;
            cout << "Page " << page << ": HIT";
        } else {
            pageFault++;

            cout << "Page " << page << ": PAGE FAULT";

            if (frames.size() < static_cast<size_t>(jumlahFrame)) {
                frames.push_back(page);

                cout << " | Dimuat ke frame baru";
            } else {
                cout << " | Mengganti page "
                     << frames[nextVictim];

                frames[nextVictim] = page;

                nextVictim = (nextVictim + 1) % jumlahFrame;
            }
        }

        cout << " | Frame: ";

        for (int f : frames) {
            cout << f << " ";
        }

        cout << endl;
    }

    cout << "\n=== HASIL DEMAND PAGING ===\n";
    cout << "Total Page Fault: " << pageFault << endl;
    cout << "Total Page Hit: " << pageHit << endl;

    cout << "Persentase Page Fault: "
         << fixed << setprecision(2)
         << (double)pageFault / jumlahReferensi * 100
         << "%\n";

    cout << "Algoritma penggantian: FIFO\n";
}

// ===============================
// PAGE REPLACEMENT
// ===============================

void pageReplacement() {
    cout << "\n=== PAGE REPLACEMENT ===\n";

    cout << "1. FIFO\n";
    cout << "2. LRU\n";
    cout << "3. Optimal\n";

    int pilihan = inputAngka("Pilih algoritma: ", 1, 3);

    int jumlahFrame = inputAngka(
        "Jumlah frame: ", 1, 20
    );

    int jumlahReferensi = inputAngka(
        "Jumlah referensi page: ", 1, 100
    );

    vector<int> pages(jumlahReferensi);

    cout << "\nMasukkan reference string:\n";

    for (int i = 0; i < jumlahReferensi; i++) {
        pages[i] = inputAngka(
            "Page ke-" + to_string(i + 1) + ": "
        );
    }

    vector<int> frames;
    vector<int> lastUsed;

    int pageFault = 0;
    int pageHit = 0;
    int fifoPointer = 0;

    cout << "\n=== PROSES SIMULASI ===\n";

    for (int i = 0; i < jumlahReferensi; i++) {
        int page = pages[i];

        auto it = find(frames.begin(), frames.end(), page);

        if (it != frames.end()) {
            pageHit++;

            int posisi = distance(frames.begin(), it);

            if (pilihan == 2) {
                lastUsed[posisi] = i;
            }

            cout << "Page " << page << ": HIT ";
        } else {
            pageFault++;

            cout << "Page " << page << ": FAULT ";

            if (frames.size() < static_cast<size_t>(jumlahFrame)) {
                frames.push_back(page);
                lastUsed.push_back(i);
            } else {
                int victim = 0;

                if (pilihan == 1) {
                    // FIFO
                    victim = fifoPointer;

                    fifoPointer = (fifoPointer + 1) % jumlahFrame;
                }

                else if (pilihan == 2) {
                    // LRU
                    victim = min_element(
                        lastUsed.begin(),
                        lastUsed.end()
                    ) - lastUsed.begin();
                }

                else {
                    // OPTIMAL
                    int farthest = -1;

                    for (int j = 0; j < jumlahFrame; j++) {
                        int nextUse = -1;

                        for (int k = i + 1; k < jumlahReferensi; k++) {
                            if (pages[k] == frames[j]) {
                                nextUse = k;
                                break;
                            }
                        }

                        if (nextUse == -1) {
                            victim = j;
                            farthest = jumlahReferensi + 1;
                            break;
                        }

                        if (nextUse > farthest) {
                            farthest = nextUse;
                            victim = j;
                        }
                    }
                }

                frames[victim] = page;
                lastUsed[victim] = i;
            }
        }

        cout << "| Frame: ";

        for (int f : frames) {
            cout << f << " ";
        }

        cout << endl;
    }

    cout << "\n=== HASIL SIMULASI ===\n";

    if (pilihan == 1)
        cout << "Algoritma: FIFO\n";
    else if (pilihan == 2)
        cout << "Algoritma: LRU\n";
    else
        cout << "Algoritma: Optimal\n";

    cout << "Total referensi: " << jumlahReferensi << endl;
    cout << "Total Page Fault: " << pageFault << endl;
    cout << "Total Page Hit: " << pageHit << endl;

    cout << "Page Fault Rate: "
         << fixed << setprecision(2)
         << (double)pageFault / jumlahReferensi * 100
         << "%\n";

    cout << "Page Hit Rate: "
         << (double)pageHit / jumlahReferensi * 100
         << "%\n";
}

// ===============================
// THRASHING
// ===============================

void thrashing() {
    cout << "\n=== THRASHING ===\n";

    int pageFault = inputAngka(
        "Jumlah page fault: "
    );

    int totalAccess = inputAngka(
        "Total akses memori: ", 1
    );

    if (pageFault > totalAccess) {
        cout << "Jumlah page fault tidak boleh melebihi total akses.\n";
        return;
    }

    double rasio =
        (double)pageFault / totalAccess * 100;

    cout << "\n=== HASIL ANALISIS ===\n";

    cout << "Page Fault: " << pageFault << endl;
    cout << "Total akses: " << totalAccess << endl;

    cout << "Page Fault Rate: "
         << fixed << setprecision(2)
         << rasio << "%\n";

    cout << "\nAnalisis berdasarkan indikator simulasi:\n";

    if (rasio >= 50) {
        cout << "Indikasi page fault tinggi.\n";
        cout << "Kondisi berpotensi menunjukkan thrashing.\n";
    } else if (rasio >= 20) {
        cout << "Page fault cukup tinggi.\n";
        cout << "Perlu pemantauan penggunaan memori.\n";
    } else {
        cout << "Page fault relatif rendah.\n";
        cout << "Belum terdapat indikasi thrashing dari rasio ini.\n";
    }

    cout << "\nThrashing terjadi ketika sistem terlalu sering\n";
    cout << "memuat dan mengganti page sehingga kinerja menurun.\n";

    cout << "Catatan: Persentase ini hanya indikator sederhana,\n";
    cout << "bukan diagnosis thrashing pada sistem operasi nyata.\n";
}

// ===============================
// MENU VIRTUAL MEMORY
// ===============================

void virtualMemoryManagement() {
    int pilihan;

    do {
        cout << "\n========================================\n";
        cout << "       VIRTUAL MEMORY MANAGEMENT\n";
        cout << "========================================\n";
        cout << "1. Paging\n";
        cout << "2. Segmentation\n";
        cout << "3. Demand Paging\n";
        cout << "4. Page Replacement\n";
        cout << "5. Thrashing\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "========================================\n";

        pilihan = inputAngka("Pilih menu: ", 0, 5);

        switch (pilihan) {
            case 1:
                paging();
                break;

            case 2:
                segmentation();
                break;

            case 3:
                demandPaging();
                break;

            case 4:
                pageReplacement();
                break;

            case 5:
                thrashing();
                break;

            case 0:
                cout << "Kembali ke Menu Utama...\n";
                break;
        }

    } while (pilihan != 0);
}