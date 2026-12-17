#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <string>
#include <limits>
#include <iomanip>

#include "mass_storage.h"

using namespace std;

const int DISK_MAX = 199;

// ===============================
// INPUT VALIDATION
// ===============================

static int inputMassAngka(string pesan, int minimum, int maksimum) {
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
// MENAMPILKAN HASIL
// ===============================

static void tampilkanHasil(
    string nama,
    vector<int> urutan,
    int head
) {
    long long total = 0;
    int posisi = head;

    cout << "\nUrutan pergerakan head:\n";
    cout << posisi;

    for (int cylinder : urutan) {
        total += abs(posisi - cylinder);
        posisi = cylinder;

        cout << " -> " << cylinder;
    }

    cout << "\n\nTotal perpindahan head: "
         << total << " cylinder\n";

    cout << "Algoritma: " << nama << endl;
}

// ===============================
// FCFS
// ===============================

static vector<int> fcfs(vector<int> request) {
    return request;
}

// ===============================
// SSTF
// ===============================

static vector<int> sstf(vector<int> request, int head) {
    vector<int> hasil;
    vector<bool> selesai(request.size(), false);

    for (int i = 0; i < (int)request.size(); i++) {
        int terdekat = -1;
        int jarakMinimum = numeric_limits<int>::max();

        for (int j = 0; j < (int)request.size(); j++) {
            if (!selesai[j]) {
                int jarak = abs(head - request[j]);

                if (jarak < jarakMinimum) {
                    jarakMinimum = jarak;
                    terdekat = j;
                }
            }
        }

        selesai[terdekat] = true;
        hasil.push_back(request[terdekat]);

        head = request[terdekat];
    }

    return hasil;
}

// ===============================
// SCAN
// ===============================

static vector<int> scanDisk(
    vector<int> request,
    int head,
    int arah
) {
    vector<int> kiri, kanan, hasil;

    for (int x : request) {
        if (x < head)
            kiri.push_back(x);
        else
            kanan.push_back(x);
    }

    sort(kiri.begin(), kiri.end());
    sort(kanan.begin(), kanan.end());

    if (arah == 1) {
        // Bergerak ke cylinder lebih besar.
        for (int x : kanan)
            hasil.push_back(x);

        if (!kiri.empty()) {
            if (hasil.empty() || hasil.back() != DISK_MAX)
                hasil.push_back(DISK_MAX);

            for (int i = (int)kiri.size() - 1; i >= 0; i--)
                hasil.push_back(kiri[i]);
        }
    } else {
        // Bergerak ke cylinder lebih kecil.
        for (int i = (int)kiri.size() - 1; i >= 0; i--)
            hasil.push_back(kiri[i]);

        if (!kanan.empty()) {
            if (hasil.empty() || hasil.back() != 0)
                hasil.push_back(0);

            for (int x : kanan)
                hasil.push_back(x);
        }
    }

    return hasil;
}

// ===============================
// C-SCAN
// ===============================

static vector<int> cscanDisk(
    vector<int> request,
    int head,
    int arah
) {
    vector<int> kiri, kanan, hasil;

    for (int x : request) {
        if (x < head)
            kiri.push_back(x);
        else
            kanan.push_back(x);
    }

    sort(kiri.begin(), kiri.end());
    sort(kanan.begin(), kanan.end());

    if (arah == 1) {
        // Bergerak ke cylinder lebih besar.
        for (int x : kanan)
            hasil.push_back(x);

        if (!kiri.empty()) {
            hasil.push_back(DISK_MAX);
            hasil.push_back(0);

            for (int x : kiri)
                hasil.push_back(x);
        }
    } else {
        // Bergerak ke cylinder lebih kecil.
        for (int i = (int)kiri.size() - 1; i >= 0; i--)
            hasil.push_back(kiri[i]);

        if (!kanan.empty()) {
            hasil.push_back(0);
            hasil.push_back(DISK_MAX);

            for (int i = (int)kanan.size() - 1; i >= 0; i--)
                hasil.push_back(kanan[i]);
        }
    }

    return hasil;
}

// ===============================
// LOOK
// ===============================

static vector<int> lookDisk(
    vector<int> request,
    int head,
    int arah
) {
    vector<int> kiri, kanan, hasil;

    for (int x : request) {
        if (x < head)
            kiri.push_back(x);
        else
            kanan.push_back(x);
    }

    sort(kiri.begin(), kiri.end());
    sort(kanan.begin(), kanan.end());

    if (arah == 1) {
        for (int x : kanan)
            hasil.push_back(x);

        for (int i = (int)kiri.size() - 1; i >= 0; i--)
            hasil.push_back(kiri[i]);
    } else {
        for (int i = (int)kiri.size() - 1; i >= 0; i--)
            hasil.push_back(kiri[i]);

        for (int x : kanan)
            hasil.push_back(x);
    }

    return hasil;
}

// ===============================
// C-LOOK
// ===============================

static vector<int> clookDisk(
    vector<int> request,
    int head,
    int arah
) {
    vector<int> kiri, kanan, hasil;

    for (int x : request) {
        if (x < head)
            kiri.push_back(x);
        else
            kanan.push_back(x);
    }

    sort(kiri.begin(), kiri.end());
    sort(kanan.begin(), kanan.end());

    if (arah == 1) {
        for (int x : kanan)
            hasil.push_back(x);

        for (int x : kiri)
            hasil.push_back(x);
    } else {
        for (int i = (int)kiri.size() - 1; i >= 0; i--)
            hasil.push_back(kiri[i]);

        for (int i = (int)kanan.size() - 1; i >= 0; i--)
            hasil.push_back(kanan[i]);
    }

    return hasil;
}

// ===============================
// INFORMASI HDD DAN SSD
// ===============================

static void informasiStorage() {
    int pilih;

    do {
        cout << "\n=== HDD, SSD, DAN RAID ===\n";
        cout << "1. HDD\n";
        cout << "2. SSD\n";
        cout << "3. RAID\n";
        cout << "0. Kembali\n";

        pilih = inputMassAngka("Pilih: ", 0, 3);

        switch (pilih) {
            case 1:
                cout << "\n=== HDD ===\n";
                cout << "- Hard Disk Drive.\n";
                cout << "- Menggunakan piringan magnetik.\n";
                cout << "- Memiliki komponen mekanis.\n";
                cout << "- Menggunakan read/write head.\n";
                cout << "- Waktu akses dipengaruhi pergerakan mekanis.\n";
                break;

            case 2:
                cout << "\n=== SSD ===\n";
                cout << "- Solid State Drive.\n";
                cout << "- Menggunakan memori flash.\n";
                cout << "- Tidak memiliki komponen bergerak.\n";
                cout << "- Waktu akses lebih rendah dibanding HDD.\n";
                cout << "- Menggunakan controller untuk mengelola data.\n";
                break;

            case 3:
                cout << "\n=== RAID ===\n";
                cout << "RAID 0: Striping, tanpa redundansi.\n";
                cout << "RAID 1: Mirroring, salinan data.\n";
                cout << "RAID 5: Striping dengan distributed parity.\n";
                cout << "RAID 6: Striping dengan double parity.\n";
                cout << "RAID 10: Gabungan mirroring dan striping.\n";
                break;
        }

    } while (pilih != 0);
}

// ===============================
// SIMULASI RAID
// ===============================

static void simulasiRAID() {
    cout << "\n=== SIMULASI RAID ===\n";

    cout << "1. RAID 0\n";
    cout << "2. RAID 1\n";
    cout << "3. RAID 5\n";
    cout << "4. RAID 6\n";
    cout << "5. RAID 10\n";

    int pilihan = inputMassAngka("Pilih RAID: ", 1, 5);

    int jumlahDisk = inputMassAngka(
        "Jumlah disk: ", 2, 20
    );

    int kapasitasDisk = inputMassAngka(
        "Kapasitas setiap disk (GB): ", 1, 100000
    );

    int minimumDisk = 2;
    int kapasitasEfektif = 0;
    string nama;
    string keterangan;
    string toleransi;

    switch (pilihan) {
        case 1:
            nama = "RAID 0";
            minimumDisk = 2;
            kapasitasEfektif = jumlahDisk * kapasitasDisk;
            keterangan = "Striping";
            toleransi = "Tidak memiliki toleransi kegagalan disk.";
            break;

        case 2:
            nama = "RAID 1";
            minimumDisk = 2;
            kapasitasEfektif = kapasitasDisk;
            keterangan = "Mirroring";
            toleransi = "Dapat bertahan jika salah satu disk gagal.";
            break;

        case 3:
            nama = "RAID 5";
            minimumDisk = 3;
            kapasitasEfektif = (jumlahDisk - 1) * kapasitasDisk;
            keterangan = "Striping dengan distributed parity";
            toleransi = "Dapat bertahan dari kegagalan satu disk.";
            break;

        case 4:
            nama = "RAID 6";
            minimumDisk = 4;
            kapasitasEfektif = (jumlahDisk - 2) * kapasitasDisk;
            keterangan = "Striping dengan double parity";
            toleransi = "Dapat bertahan dari kegagalan dua disk.";
            break;

        case 5:
            nama = "RAID 10";
            minimumDisk = 4;
            kapasitasEfektif = (jumlahDisk / 2) * kapasitasDisk;
            keterangan = "Mirroring dan striping";
            toleransi = "Toleransi bergantung pada disk yang gagal.";
            break;
    }

    if (jumlahDisk < minimumDisk) {
        cout << "\nJumlah disk tidak mencukupi untuk " << nama << ".\n";
        cout << "Minimal disk: " << minimumDisk << endl;
        return;
    }

    if (pilihan == 5 && jumlahDisk % 2 != 0) {
        cout << "\nRAID 10 membutuhkan jumlah disk genap.\n";
        return;
    }

    cout << "\n=== HASIL SIMULASI RAID ===\n";
    cout << "Konfigurasi: " << nama << endl;
    cout << "Jumlah disk: " << jumlahDisk << endl;
    cout << "Kapasitas setiap disk: " << kapasitasDisk << " GB\n";
    cout << "Metode: " << keterangan << endl;

    cout << "Total kapasitas fisik: "
         << (long long)jumlahDisk * kapasitasDisk
         << " GB\n";

    cout << "Kapasitas efektif: "
         << kapasitasEfektif << " GB\n";

    cout << "Kapasitas untuk redundansi: "
         << (long long)jumlahDisk * kapasitasDisk
            - kapasitasEfektif
         << " GB\n";

    cout << "Toleransi kegagalan: " << toleransi << endl;

    cout << "\nCatatan: Ini simulasi perhitungan kapasitas RAID,\n";
    cout << "bukan pembuatan array disk secara fisik.\n";
}

// ===============================
// DISK SCHEDULING
// ===============================

static void simulasiDiskScheduling() {
    cout << "\n=== DISK SCHEDULING ===\n";

    cout << "1. FCFS\n";
    cout << "2. SSTF\n";
    cout << "3. SCAN\n";
    cout << "4. C-SCAN\n";
    cout << "5. LOOK\n";
    cout << "6. C-LOOK\n";

    int pilih = inputMassAngka(
        "Pilih algoritma: ", 1, 6
    );

    int head = inputMassAngka(
        "Posisi awal head (0-199): ", 0, DISK_MAX
    );

    int jumlah = inputMassAngka(
        "Jumlah request: ", 1, 100
    );

    vector<int> request(jumlah);

    cout << "\nMasukkan request disk (0-199):\n";

    for (int i = 0; i < jumlah; i++) {
        request[i] = inputMassAngka(
            "Request " + to_string(i + 1) + ": ",
            0,
            DISK_MAX
        );
    }

    int arah = 1;

    if (pilih >= 3) {
        cout << "\nArah pergerakan head:\n";
        cout << "1. Menuju cylinder lebih besar\n";
        cout << "2. Menuju cylinder lebih kecil\n";

        arah = inputMassAngka("Pilih arah: ", 1, 2);
    }

    vector<int> hasil;
    string nama;

    switch (pilih) {
        case 1:
            nama = "FCFS";
            hasil = fcfs(request);
            break;

        case 2:
            nama = "SSTF";
            hasil = sstf(request, head);
            break;

        case 3:
            nama = "SCAN";
            hasil = scanDisk(request, head, arah);
            break;

        case 4:
            nama = "C-SCAN";
            hasil = cscanDisk(request, head, arah);
            break;

        case 5:
            nama = "LOOK";
            hasil = lookDisk(request, head, arah);
            break;

        case 6:
            nama = "C-LOOK";
            hasil = clookDisk(request, head, arah);
            break;
    }

    cout << "\n=== HASIL SIMULASI ===\n";

    tampilkanHasil(nama, hasil, head);
}

// ===============================
// MENU MASS STORAGE
// ===============================

void massStorageManagement() {
    int pilih;

    do {
        cout << "\n========================================\n";
        cout << "       MASS STORAGE MANAGEMENT\n";
        cout << "========================================\n";
        cout << "1. Disk Scheduling\n";
        cout << "2. Informasi HDD, SSD, dan RAID\n";
        cout << "3. Simulasi RAID\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "========================================\n";

        pilih = inputMassAngka("Pilih menu: ", 0, 3);

        switch (pilih) {
            case 1:
                simulasiDiskScheduling();
                break;

            case 2:
                informasiStorage();
                break;

            case 3:
                simulasiRAID();
                break;

            case 0:
                cout << "Kembali ke Menu Utama...\n";
                break;
        }

    } while (pilih != 0);
}