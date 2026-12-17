#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <string>
#include <limits>
#include <iomanip>

#include "mass_storage.h"
#include "input.h"

using namespace std;

static int DISK_MAX = 199;   // batas silinder, ditentukan pengguna

// ===============================
// INPUT VALIDATION
// ===============================

// ===============================
// MENAMPILKAN HASIL
// ===============================

static long long tampilkanHasil(string nama, vector<int> urutan, int head) {
    long long total = 0;
    int posisi = head;
    cout << "\n=== " << nama << " ===\n";
    for (int cylinder : urutan) {
        int jarak = abs(posisi - cylinder);
        cout << "  " << posisi << " -> " << cylinder << " = " << jarak << endl;
        total += jarak;
        posisi = cylinder;
    }
    cout << "Total perpindahan head: " << total << " cylinder\n";
    return total;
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

        pilih = inputAngka("Pilih: ", 0, 3);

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

// Ilustrasi pembagian blok data (A, B, ...) dan parity (P, Q) ke tiap disk
static void gambarRAID(int jenis, int n) {
    cout << "\nPembagian data:\n";
    for (int d = 0; d < n; d++) cout << "Disk" << d << "\t";
    cout << endl;
    char data = 'A';
    for (int baris = 0; baris < 4; baris++) {
        vector<string> sel(n);
        if (jenis == 1) {
            for (int d = 0; d < n; d++) sel[d] = string("A") + to_string(baris * n + d);
        } else if (jenis == 2) {
            for (int d = 0; d < n; d++) sel[d] = string(1, data + baris);
        } else if (jenis == 5) {
            for (int d = 0; d < n; d++) sel[d] = string("A") + to_string(baris * n / 2 + d / 2);
        } else {
            int p = n - 1 - (baris % n);              // posisi parity berputar
            int q = (jenis == 4) ? (p + n - 1) % n : -1;
            int k = baris * (n - (jenis == 4 ? 2 : 1));
            for (int d = 0; d < n; d++) {
                if (d == p) sel[d] = "P" + to_string(baris);
                else if (d == q) sel[d] = "Q" + to_string(baris);
                else sel[d] = "A" + to_string(k++);
            }
        }
        for (auto& x : sel) cout << x << "\t";
        cout << endl;
    }
}

static void simulasiRAID() {
    cout << "\n=== SIMULASI RAID ===\n";

    cout << "1. RAID 0\n";
    cout << "2. RAID 1\n";
    cout << "3. RAID 5\n";
    cout << "4. RAID 6\n";
    cout << "5. RAID 10\n";

    int pilihan = inputAngka("Pilih RAID: ", 1, 5);

    int jumlahDisk = inputAngka(
        "Jumlah disk: ", 2, 20
    );

    int kapasitasDisk = inputAngka(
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

    gambarRAID(pilihan, jumlahDisk);

    cout << "\nCatatan: Ini simulasi perhitungan kapasitas RAID,\n";
    cout << "bukan pembuatan array disk secara fisik.\n";
}

static void simulasiDiskScheduling() {
    cout << "\n=== DISK SCHEDULING ===\n";
    cout << "1. FCFS\n2. SSTF\n3. SCAN\n4. C-SCAN\n5. LOOK\n6. C-LOOK\n7. Bandingkan semua\n";
    int pilih = inputAngka("Pilih algoritma: ", 1, 7);
    DISK_MAX = inputAngka("Nomor silinder terbesar (rentang 0 - N): ", 1, 100000);
    int head = inputAngka("Posisi awal head: ", 0, DISK_MAX);
    int jumlah = inputAngka("Jumlah request: ", 1, 100);
    vector<int> request = inputVektor("Request ke-", jumlah, 0, DISK_MAX);

    int arah = 1;
    if (pilih >= 3)
        arah = inputAngka("Arah awal (1 = ke silinder besar, 2 = ke silinder kecil): ", 1, 2);

    const string nama[] = {"", "FCFS", "SSTF", "SCAN", "C-SCAN", "LOOK", "C-LOOK"};
    auto urutan = [&](int a) {
        switch (a) {
            case 1: return fcfs(request);
            case 2: return sstf(request, head);
            case 3: return scanDisk(request, head, arah);
            case 4: return cscanDisk(request, head, arah);
            case 5: return lookDisk(request, head, arah);
            default: return clookDisk(request, head, arah);
        }
    };

    if (pilih < 7) {
        tampilkanHasil(nama[pilih], urutan(pilih), head);
        return;
    }
    long long total[7];
    for (int a = 1; a <= 6; a++) total[a] = tampilkanHasil(nama[a], urutan(a), head);
    cout << "\n=== RINGKASAN TOTAL SEEK DISTANCE ===\n";
    for (int a = 1; a <= 6; a++) cout << left << setw(8) << nama[a] << ": " << total[a] << endl;
    cout << "Catatan: lompatan balik pada C-SCAN dan C-LOOK ikut dihitung.\n";
}

static void konsepDisk() {
    cout << "\n=== STRUKTUR DISK ===\n"
         << "Platter : piringan magnetik.\n"
         << "Track   : lingkaran pada permukaan platter.\n"
         << "Sector  : potongan track, satuan baca/tulis terkecil.\n"
         << "Cylinder: kumpulan track berposisi sama di semua platter.\n"
         << "SSD tidak punya head, jadi tidak ada seek time mekanis.\n"
         << "\n=== SECONDARY STORAGE ===\n"
         << "Low-level formatting : membagi disk menjadi sector.\n"
         << "High-level formatting: membuat struktur file system.\n"
         << "Boot block           : berisi program awal untuk memuat sistem operasi.\n"
         << "Bad block            : sector rusak, dipetakan ke sector cadangan.\n";

    cout << "\n=== SIMULASI BAD BLOCK REMAPPING (tidak menyentuh disk asli) ===\n";
    int sektor = inputAngka("Jumlah sector: ", 1, 1000);
    int cadangan = inputAngka("Jumlah sector cadangan: ", 0, 100);
    int rusak = inputAngka("Jumlah bad block: ", 0, sektor);
    vector<int> sudah;
    int terpakai = 0;
    while ((int)sudah.size() < rusak) {
        int b = inputAngka("Nomor sector rusak: ", 0, sektor - 1);
        if (find(sudah.begin(), sudah.end(), b) != sudah.end()) {
            cout << "Sector sudah ditandai.\n";
            continue;
        }
        sudah.push_back(b);
        if (terpakai < cadangan)
            cout << "Sector " << b << " -> cadangan " << sektor + terpakai++ << endl;
        else
            cout << "Sector " << b << " -> cadangan habis, sector tidak dapat dipakai\n";
    }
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
        cout << "4. Struktur Disk, Formatting, Boot & Bad Block\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "========================================\n";

        pilih = inputAngka("Pilih menu: ", 0, 4);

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

            case 4:
                konsepDisk();
                break;

            case 0:
                cout << "Kembali ke Menu Utama...\n";
                break;
        }

    } while (pilih != 0);
}