
#include <iostream>
#include <vector>
#include <algorithm>
#include "deadlock_management.h"

using namespace std;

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
    cout << "\n=== DEADLOCK PREVENTION ===\n";
    cout << "Strategi pencegahan deadlock:\n";
    cout << "1. Menghilangkan Mutual Exclusion jika memungkinkan.\n";
    cout << "2. Meminta semua resource di awal.\n";
    cout << "3. Mengizinkan preemption pada resource tertentu.\n";
    cout << "4. Mengatur urutan permintaan resource.\n";
}

// ===============================
// BANKER'S ALGORITHM
// ===============================

void bankersAlgorithm() {
    int n, m;

    cout << "\n=== BANKER'S ALGORITHM ===\n";
    cout << "Jumlah proses: ";
    cin >> n;
    cout << "Jumlah jenis resource: ";
    cin >> m;

    if (n <= 0 || m <= 0 || n > 20 || m > 20) {
        cout << "Jumlah proses/resource tidak valid.\n";
        return;
    }

    vector<vector<int>> allocation(n, vector<int>(m));
    vector<vector<int>> maximum(n, vector<int>(m));
    vector<vector<int>> need(n, vector<int>(m));
    vector<int> available(m);

    cout << "\nMasukkan Allocation Matrix:\n";
    for (int i = 0; i < n; i++) {
        cout << "P" << i << ": ";
        for (int j = 0; j < m; j++) {
            cin >> allocation[i][j];
            if (allocation[i][j] < 0) {
                cout << "Nilai tidak boleh negatif.\n";
                return;
            }
        }
    }

    cout << "\nMasukkan Maximum Matrix:\n";
    for (int i = 0; i < n; i++) {
        cout << "P" << i << ": ";
        for (int j = 0; j < m; j++) {
            cin >> maximum[i][j];
            if (maximum[i][j] < allocation[i][j]) {
                cout << "Maximum tidak boleh lebih kecil dari Allocation.\n";
                return;
            }
        }
    }

    cout << "\nMasukkan Available Vector:\n";
    for (int j = 0; j < m; j++) {
        cin >> available[j];
        if (available[j] < 0) {
            cout << "Nilai tidak boleh negatif.\n";
            return;
        }
    }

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
// DEADLOCK DETECTION
// ===============================

void deadlockDetection() {
    cout << "\n=== DEADLOCK DETECTION ===\n";
    cout << "Simulasi sederhana:\n";
    cout << "P1 menunggu resource milik P2.\n";
    cout << "P2 menunggu resource milik P1.\n";
    cout << "Terjadi circular wait.\n";
    cout << "Indikasi: Deadlock terdeteksi.\n";
}

// ===============================
// DEADLOCK RECOVERY
// ===============================

void deadlockRecovery() {
    cout << "\n=== DEADLOCK RECOVERY ===\n";
    cout << "Metode pemulihan:\n";
    cout << "1. Menghentikan salah satu proses.\n";
    cout << "2. Menghentikan seluruh proses yang terlibat.\n";
    cout << "3. Mengambil kembali resource tertentu.\n";
    cout << "4. Mengulang proses setelah resource tersedia.\n";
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
        cout << "Pilih menu: ";

        cin >> pilihan;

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
