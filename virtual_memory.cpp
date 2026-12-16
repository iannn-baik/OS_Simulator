
#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include "virtual_memory.h"

using namespace std;

// ===============================
// PAGING
// ===============================

void paging() {
    int pageSize, logicalAddress;

    cout << "\n=== PAGING ===\n";
    cout << "Masukkan ukuran page: ";
    cin >> pageSize;

    cout << "Masukkan logical address: ";
    cin >> logicalAddress;

    if (pageSize <= 0 || logicalAddress < 0) {
        cout << "Input tidak valid.\n";
        return;
    }

    int pageNumber = logicalAddress / pageSize;
    int offset = logicalAddress % pageSize;

    cout << "\nPage Number: " << pageNumber << endl;
    cout << "Offset: " << offset << endl;
    cout << "Physical address membutuhkan page table.\n";
}

// ===============================
// SEGMENTATION
// ===============================

void segmentation() {
    int base, limit, offset;

    cout << "\n=== SEGMENTATION ===\n";
    cout << "Masukkan base address: ";
    cin >> base;

    cout << "Masukkan limit segment: ";
    cin >> limit;

    cout << "Masukkan offset: ";
    cin >> offset;

    if (base < 0 || limit <= 0 || offset < 0) {
        cout << "Input tidak valid.\n";
        return;
    }

    if (offset >= limit) {
        cout << "Segment fault: offset di luar batas.\n";
    } else {
        cout << "Physical address: " << base + offset << endl;
    }
}

// ===============================
// DEMAND PAGING
// ===============================

void demandPaging() {
    int jumlahPage, page;

    cout << "\n=== DEMAND PAGING ===\n";
    cout << "Jumlah page dalam memori: ";
    cin >> jumlahPage;

    if (jumlahPage <= 0 || jumlahPage > 100) {
        cout << "Jumlah page tidak valid.\n";
        return;
    }

    vector<int> loaded(jumlahPage, -1);

    cout << "\nMasukkan nomor page yang diminta (-1 untuk selesai):\n";

    while (true) {
        cout << "Page: ";
        cin >> page;

        if (page == -1) break;

        if (page < 0) {
            cout << "Nomor page tidak valid.\n";
            continue;
        }

        bool found = false;

        for (int p : loaded) {
            if (p == page) {
                found = true;
                break;
            }
        }

        if (found) {
            cout << "Page " << page << " sudah berada di memori.\n";
        } else {
            int kosong = -1;

            for (int i = 0; i < jumlahPage; i++) {
                if (loaded[i] == -1) {
                    kosong = i;
                    break;
                }
            }

            if (kosong != -1) {
                loaded[kosong] = page;
                cout << "Page Fault! Page " << page
                     << " dimuat ke frame " << kosong << ".\n";
            } else {
                cout << "Page Fault! Memori penuh.\n";
                cout << "Gunakan Page Replacement untuk mengganti page.\n";
            }
        }
    }

    cout << "\nIsi frame akhir:\n";

    for (int i = 0; i < jumlahPage; i++) {
        cout << "Frame " << i << ": ";

        if (loaded[i] == -1)
            cout << "Kosong";
        else
            cout << loaded[i];

        cout << endl;
    }
}

// ===============================
// PAGE REPLACEMENT
// ===============================

void pageReplacement() {
    int jumlahFrame, jumlahReferensi, pilihan;

    cout << "\n=== PAGE REPLACEMENT ===\n";
    cout << "1. FIFO\n";
    cout << "2. LRU\n";
    cout << "3. Optimal\n";
    cout << "Pilih algoritma: ";
    cin >> pilihan;

    if (pilihan < 1 || pilihan > 3) {
        cout << "Pilihan tidak valid.\n";
        return;
    }

    cout << "Jumlah frame: ";
    cin >> jumlahFrame;

    if (jumlahFrame <= 0 || jumlahFrame > 20) {
        cout << "Jumlah frame tidak valid.\n";
        return;
    }

    cout << "Jumlah referensi page: ";
    cin >> jumlahReferensi;

    if (jumlahReferensi <= 0 || jumlahReferensi > 100) {
        cout << "Jumlah referensi tidak valid.\n";
        return;
    }

    vector<int> pages(jumlahReferensi);

    cout << "Masukkan reference string:\n";

    for (int i = 0; i < jumlahReferensi; i++) {
        cin >> pages[i];

        if (pages[i] < 0) {
            cout << "Nomor page tidak boleh negatif.\n";
            return;
        }
    }

    vector<int> frames;
    vector<int> lastUsed;
    int pageFault = 0;

    cout << "\n=== PROSES SIMULASI ===\n";

    for (int i = 0; i < jumlahReferensi; i++) {
        int page = pages[i];

        auto it = find(frames.begin(), frames.end(), page);

        if (it != frames.end()) {
            if (pilihan == 2) {
                lastUsed[distance(frames.begin(), it)] = i;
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
                    victim = 0;
                } else if (pilihan == 2) {
                    victim = min_element(
                        lastUsed.begin(), lastUsed.end()
                    ) - lastUsed.begin();
                } else {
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

    cout << "\nTotal Page Fault: " << pageFault << endl;
    cout << "Total Page Hit: " << jumlahReferensi - pageFault << endl;

    if (pilihan == 1)
        cout << "Algoritma: FIFO\n";
    else if (pilihan == 2)
        cout << "Algoritma: LRU\n";
    else
        cout << "Algoritma: Optimal\n";
}

// ===============================
// THRASHING
// ===============================

void thrashing() {
    int pageFault, totalAccess;

    cout << "\n=== THRASHING ===\n";
    cout << "Masukkan jumlah page fault: ";
    cin >> pageFault;

    cout << "Masukkan total akses memori: ";
    cin >> totalAccess;

    if (pageFault < 0 || totalAccess <= 0 ||
        pageFault > totalAccess) {
        cout << "Input tidak valid.\n";
        return;
    }

    double rasio = static_cast<double>(pageFault)
                   / totalAccess * 100;

    cout << "\nPage Fault: " << pageFault << endl;
    cout << "Total akses: " << totalAccess << endl;
    cout << "Rasio page fault: " << fixed
         << setprecision(2) << rasio << "%\n";

    cout << "Rasio ini merupakan indikator sederhana,\n";
    cout << "bukan penentu tunggal terjadinya thrashing.\n";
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
        cout << "Pilih menu: ";

        cin >> pilihan;

        switch (pilihan) {
            case 1: paging(); break;
            case 2: segmentation(); break;
            case 3: demandPaging(); break;
            case 4: pageReplacement(); break;
            case 5: thrashing(); break;
            case 0: cout << "Kembali ke Menu Utama...\n"; break;
            default: cout << "Pilihan tidak valid!\n";
        }

    } while (pilihan != 0);
}
