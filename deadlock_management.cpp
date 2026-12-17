#include <iostream>
#include <vector>
#include <algorithm>
#include "deadlock_management.h"

#include <mutex>
#include <thread>
#include "input.h"

using namespace std;

typedef vector<vector<int>> Matriks;

static Matriks inputMatriks(const string& judul, int n, int m) {
    cout << "\n" << judul << " (baris = proses, kolom = resource):\n";
    Matriks x(n, vector<int>(m));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            x[i][j] = inputAngka("P" + to_string(i) + " R" + to_string(j) + ": ");
    return x;
}

// ===============================
// COFFMAN CONDITIONS
// ===============================

void coffmanConditions() {
    cout << "\n=== COFFMAN CONDITIONS ===\n";
    cout << "1. Mutual Exclusion\n";
    cout << "   Resource hanya dapat digunakan satu proses.\n";
    cout << "2. Hold and Wait\n";
    cout << "   Proses menahan resource sambil menunggu resource lain.\n";
    cout << "3. No Preemption\n";
    cout << "   Resource tidak dapat diambil paksa.\n";
    cout << "4. Circular Wait\n";
    cout << "   Proses saling menunggu membentuk lingkaran.\n";
}

// ===============================
// DEADLOCK PREVENTION
// ===============================

void deadlockPrevention() {
    cout << "\n=== DEADLOCK PREVENTION: URUTAN RESOURCE ===\n";
    cout << "Dua proses meminta resource R1 dan R2.\n";
    int u1 = inputAngka("P1 ingin mengunci dulu (1=R1, 2=R2): ", 1, 2);
    int u2 = inputAngka("P2 ingin mengunci dulu (1=R1, 2=R2): ", 1, 2);

    if (u1 != u2)
        cout << "Tanpa pencegahan: urutan berlawanan, circular wait BISA terjadi.\n";
    else
        cout << "Tanpa pencegahan: urutan sama, tidak terbentuk circular wait.\n";
    cout << "Aturan pencegahan: semua proses wajib mengunci R1 lalu R2.\n";

    mutex r1, r2, cetak;
    auto proses = [&](int id) {
        lock_guard<mutex> a(r1);
        { lock_guard<mutex> c(cetak); cout << "P" << id << " mengunci R1\n"; }
        lock_guard<mutex> b(r2);
        { lock_guard<mutex> c(cetak); cout << "P" << id << " mengunci R2, bekerja, lalu melepas\n"; }
    };
    thread t1(proses, 1), t2(proses, 2);
    t1.join();
    t2.join();
    cout << "Kedua proses selesai tanpa deadlock.\n";
}

// ===============================
// BANKER'S ALGORITHM
// ===============================

void bankersAlgorithm() {
    int n, m;

    cout << "\n=== BANKER'S ALGORITHM ===\n";
    n = inputAngka("Jumlah proses: ", 1, 20);
    m = inputAngka("Jumlah jenis resource: ", 1, 20);

    Matriks allocation = inputMatriks("Allocation Matrix", n, m);
    Matriks maximum(n, vector<int>(m)), need(n, vector<int>(m));
    cout << "\nMaximum Matrix:\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            maximum[i][j] = inputAngka("P" + to_string(i) + " R" + to_string(j) + ": ",
                                       allocation[i][j]);
    cout << "\nAvailable:\n";
    vector<int> available = inputVektor("R", m);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            need[i][j] = maximum[i][j] - allocation[i][j];
        }
    }

    vector<bool> finish(n, false);
    vector<int> safeSequence;
    vector<int> work = available;

    bool progress = true;

    while (progress) {
        progress = false;

        for (int i = 0; i < n; i++) {
            if (!finish[i]) {
                bool canRun = true;

                for (int j = 0; j < m; j++) {
                    if (need[i][j] > work[j]) {
                        canRun = false;
                        break;
                    }
                }

                if (canRun) {
                    for (int j = 0; j < m; j++) {
                        work[j] += allocation[i][j];
                    }

                    finish[i] = true;
                    safeSequence.push_back(i);
                    progress = true;
                }
            }
        }
    }

    cout << "\nNeed Matrix:\n";
    for (int i = 0; i < n; i++) {
        cout << "P" << i << ": ";
        for (int j = 0; j < m; j++) {
            cout << need[i][j] << " ";
        }
        cout << endl;
    }

    bool safe = safeSequence.size() == static_cast<size_t>(n);

    if (safe) {
        cout << "\nStatus: SAFE STATE\n";
        cout << "Safe Sequence: ";

        for (int i = 0; i < n; i++) {
            cout << "P" << safeSequence[i];
            if (i != n - 1) cout << " -> ";
        }

        cout << endl;
    } else {
        cout << "\nStatus: UNSAFE STATE\n";
        cout << "Tidak ditemukan safe sequence.\n";
    }
}

// ===============================
// DEADLOCK DETECTION & RECOVERY
// ===============================

// Data terakhir disimpan agar bisa dipakai menu recovery
static Matriks dAlloc, dReq;
static vector<int> dAvail;

static vector<int> cariDeadlock() {
    int n = dAlloc.size(), m = dAvail.size();
    vector<int> work = dAvail;
    vector<bool> finish(n, false);

    // proses tanpa allocation dianggap tidak bisa terlibat deadlock
    for (int i = 0; i < n; i++) {
        bool pegang = false;
        for (int x : dAlloc[i]) pegang = pegang || x > 0;
        finish[i] = !pegang;
    }

    bool maju = true;
    while (maju) {
        maju = false;
        for (int i = 0; i < n; i++) {
            if (finish[i]) continue;
            bool bisa = true;
            for (int j = 0; j < m; j++)
                if (dReq[i][j] > work[j]) bisa = false;
            if (bisa) {
                for (int j = 0; j < m; j++) work[j] += dAlloc[i][j];
                finish[i] = true;
                maju = true;
            }
        }
    }

    vector<int> macet;
    for (int i = 0; i < n; i++)
        if (!finish[i]) macet.push_back(i);
    return macet;
}

static void tampilkanDeteksi(const vector<int>& macet) {
    if (macet.empty()) {
        cout << "\nStatus: TIDAK ADA DEADLOCK\n";
        return;
    }
    cout << "\nStatus: DEADLOCK. Proses terlibat: ";
    for (int i : macet) cout << "P" << i << " ";
    cout << endl;
}

void deadlockDetection() {
    cout << "\n=== DEADLOCK DETECTION ===\n";
    int n = inputAngka("Jumlah proses: ", 1, 20);
    int m = inputAngka("Jumlah jenis resource: ", 1, 20);
    dAlloc = inputMatriks("Allocation Matrix", n, m);
    dReq = inputMatriks("Request Matrix", n, m);
    cout << "\nAvailable:\n";
    dAvail = inputVektor("R", m);
    tampilkanDeteksi(cariDeadlock());
}

void deadlockRecovery() {
    cout << "\n=== DEADLOCK RECOVERY ===\n";
    if (dAlloc.empty()) {
        cout << "Jalankan Deadlock Detection terlebih dahulu.\n";
        return;
    }
    vector<int> macet = cariDeadlock();
    tampilkanDeteksi(macet);

    while (!macet.empty()) {
        cout << "1. Terminasi proses\n2. Preempt resource dari proses\n0. Batal\n";
        int aksi = inputAngka("Pilih tindakan: ", 0, 2);
        if (aksi == 0) return;

        int p = inputAngka("Nomor proses korban: ", 0, dAlloc.size() - 1);
        bool terlibat = false;
        for (int i : macet) terlibat = terlibat || i == p;
        if (!terlibat) {
            cout << "Proses tersebut tidak terlibat deadlock.\n";
            continue;
        }

        for (size_t j = 0; j < dAvail.size(); j++) {
            dAvail[j] += dAlloc[p][j];
            // preempt: proses harus meminta ulang resource yang diambil
            if (aksi == 2) dReq[p][j] += dAlloc[p][j];
            else dReq[p][j] = 0;
            dAlloc[p][j] = 0;
        }
        cout << "Resource milik P" << p << " dilepaskan.\n";
        macet = cariDeadlock();
        tampilkanDeteksi(macet);
    }
}

// ===============================
// MENU DEADLOCK MANAGEMENT
// ===============================

void deadlockManagement() {
    int pilihan;

    do {
        cout << "\n========================================\n";
        cout << "         DEADLOCK MANAGEMENT\n";
        cout << "========================================\n";
        cout << "1. Coffman Conditions\n";
        cout << "2. Deadlock Prevention\n";
        cout << "3. Banker's Algorithm\n";
        cout << "4. Deadlock Detection\n";
        cout << "5. Deadlock Recovery\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "========================================\n";
        pilihan = inputAngka("Pilih menu: ", 0, 5);

        switch (pilihan) {
            case 1: coffmanConditions(); break;
            case 2: deadlockPrevention(); break;
            case 3: bankersAlgorithm(); break;
            case 4: deadlockDetection(); break;
            case 5: deadlockRecovery(); break;
            case 0: cout << "Kembali ke Menu Utama...\n"; break;
            default: cout << "Pilihan tidak valid!\n";
        }

    } while (pilihan != 0);
}