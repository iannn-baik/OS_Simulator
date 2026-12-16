#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <string>
using namespace std;

const int DISK_MAX = 199;

void tampilkanHasil(string nama, vector<int> urutan, int head) {
    int total = 0;
    int posisi = head;

    cout << "\nUrutan pergerakan head:\n";
    cout << posisi;

    for (int page : urutan) {
        total += abs(posisi - page);
        posisi = page;
        cout << " -> " << page;
    }

    cout << "\nTotal perpindahan head: " << total << " cylinder\n";
    cout << "Algoritma: " << nama << endl;
}

vector<int> fcfs(vector<int> request) {
    return request;
}

vector<int> sstf(vector<int> request, int head) {
    vector<int> hasil;
    vector<bool> selesai(request.size(), false);

    for (int i = 0; i < (int)request.size(); i++) {
        int terdekat = -1;
        int jarakMinimum = 999999;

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

vector<int> scanDisk(vector<int> request, int head, int arah) {
    vector<int> kiri, kanan, hasil;

    for (int x : request) {
        if (x < head) kiri.push_back(x);
        else if (x > head) kanan.push_back(x);
    }

    sort(kiri.begin(), kiri.end());
    sort(kanan.begin(), kanan.end());

    if (arah == 1) {
        for (int x : kanan) hasil.push_back(x);

        if (!kiri.empty()) {
            hasil.push_back(DISK_MAX);
            for (int i = (int)kiri.size() - 1; i >= 0; i--)
                hasil.push_back(kiri[i]);
        }
    } else {
        for (int i = (int)kiri.size() - 1; i >= 0; i--)
            hasil.push_back(kiri[i]);

        if (!kanan.empty()) {
            hasil.push_back(0);
            for (int x : kanan) hasil.push_back(x);
        }
    }

    return hasil;
}

vector<int> cscanDisk(vector<int> request, int head, int arah) {
    vector<int> kiri, kanan, hasil;

    for (int x : request) {
        if (x < head) kiri.push_back(x);
        else if (x > head) kanan.push_back(x);
    }

    sort(kiri.begin(), kiri.end());
    sort(kanan.begin(), kanan.end());

    if (arah == 1) {
        for (int x : kanan) hasil.push_back(x);

        if (!kiri.empty()) {
            hasil.push_back(DISK_MAX);
            hasil.push_back(0);
            for (int x : kiri) hasil.push_back(x);
        }
    } else {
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

vector<int> lookDisk(vector<int> request, int head, int arah) {
    vector<int> kiri, kanan, hasil;

    for (int x : request) {
        if (x < head) kiri.push_back(x);
        else if (x > head) kanan.push_back(x);
    }

    sort(kiri.begin(), kiri.end());
    sort(kanan.begin(), kanan.end());

    if (arah == 1) {
        for (int x : kanan) hasil.push_back(x);

        for (int i = (int)kiri.size() - 1; i >= 0; i--)
            hasil.push_back(kiri[i]);
    } else {
        for (int i = (int)kiri.size() - 1; i >= 0; i--)
            hasil.push_back(kiri[i]);

        for (int x : kanan) hasil.push_back(x);
    }

    return hasil;
}

vector<int> clookDisk(vector<int> request, int head, int arah) {
    vector<int> kiri, kanan, hasil;

    for (int x : request) {
        if (x < head) kiri.push_back(x);
        else if (x > head) kanan.push_back(x);
    }

    sort(kiri.begin(), kiri.end());
    sort(kanan.begin(), kanan.end());

    if (arah == 1) {
        for (int x : kanan) hasil.push_back(x);
        for (int x : kiri) hasil.push_back(x);
    } else {
        for (int i = (int)kiri.size() - 1; i >= 0; i--)
            hasil.push_back(kiri[i]);

        for (int i = (int)kanan.size() - 1; i >= 0; i--)
            hasil.push_back(kanan[i]);
    }

    return hasil;
}

void informasiStorage() {
    int pilih;

    do {
        cout << "\n=== HDD, SSD, DAN RAID ===\n";
        cout << "1. HDD\n";
        cout << "2. SSD\n";
        cout << "3. RAID\n";
        cout << "0. Kembali\n";
        cout << "Pilih: ";
        cin >> pilih;

        switch (pilih) {
            case 1:
                cout << "\nHDD (Hard Disk Drive)\n";
                cout << "- Menggunakan piringan magnetik.\n";
                cout << "- Memiliki komponen mekanis.\n";
                cout << "- Data dibaca menggunakan head.\n";
                cout << "- Memiliki waktu akses lebih tinggi dibanding SSD.\n";
                break;

            case 2:
                cout << "\nSSD (Solid State Drive)\n";
                cout << "- Menggunakan memori flash.\n";
                cout << "- Tidak memiliki komponen bergerak.\n";
                cout << "- Waktu akses data lebih cepat.\n";
                cout << "- Umumnya lebih tahan terhadap guncangan.\n";
                break;

            case 3:
                cout << "\nRAID (Redundant Array of Independent Disks)\n";
                cout << "RAID 0: Data dibagi ke beberapa disk (striping).\n";
                cout << "RAID 1: Data disalin ke disk lain (mirroring).\n";
                cout << "RAID 5: Striping dengan distributed parity.\n";
                cout << "RAID 6: Striping dengan double parity.\n";
                cout << "RAID 10: Gabungan mirroring dan striping.\n";
                break;

            case 0:
                break;

            default:
                cout << "Pilihan tidak valid!\n";
        }
    } while (pilih != 0);
}

void simulasiDiskScheduling() {
    int pilih, head, jumlah, arah;

    cout << "\n=== DISK SCHEDULING ===\n";
    cout << "1. FCFS\n";
    cout << "2. SSTF\n";
    cout << "3. SCAN\n";
    cout << "4. C-SCAN\n";
    cout << "5. LOOK\n";
    cout << "6. C-LOOK\n";
    cout << "Pilih algoritma: ";
    cin >> pilih;

    if (pilih < 1 || pilih > 6) {
        cout << "Pilihan tidak valid!\n";
        return;
    }

    cout << "Posisi awal head (0-199): ";
    cin >> head;

    if (head < 0 || head > DISK_MAX) {
        cout << "Posisi head tidak valid!\n";
        return;
    }

    cout << "Jumlah request: ";
    cin >> jumlah;

    if (jumlah <= 0 || jumlah > 100) {
        cout << "Jumlah request harus 1 sampai 100!\n";
        return;
    }

    vector<int> request(jumlah);

    cout << "Masukkan request disk (0-199):\n";
    for (int i = 0; i < jumlah; i++) {
        cin >> request[i];

        if (request[i] < 0 || request[i] > DISK_MAX) {
            cout << "Nomor cylinder tidak valid!\n";
            return;
        }
    }

    vector<int> hasil;
    string nama;

    if (pilih >= 3) {
        cout << "Arah pergerakan head:\n";
        cout << "1. Menuju cylinder lebih besar\n";
        cout << "2. Menuju cylinder lebih kecil\n";
        cout << "Pilih arah: ";
        cin >> arah;

        if (arah != 1 && arah != 2) {
            cout << "Arah tidak valid!\n";
            return;
        }
    }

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

void massStorageManagement() {
    int pilih;

    do {
        cout << "\n========================================\n";
        cout << "       MASS STORAGE MANAGEMENT\n";
        cout << "========================================\n";
        cout << "1. Disk Scheduling\n";
        cout << "2. Informasi HDD, SSD, dan RAID\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "========================================\n";
        cout << "Pilih menu: ";
        cin >> pilih;

        switch (pilih) {
            case 1:
                simulasiDiskScheduling();
                break;

            case 2:
                informasiStorage();
                break;

            case 0:
                break;

            default:
                cout << "Pilihan tidak valid!\n";
        }

    } while (pilih != 0);
}