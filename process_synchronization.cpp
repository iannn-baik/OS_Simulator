
#include <iostream>
#include <thread>
#include <mutex>
#include <semaphore>
#include <chrono>
#include <vector>

#include "process_synchronization.h"

using namespace std;

int counter = 0;
mutex mtx;
counting_semaphore<2> sem(2);
mutex coutMutex;

// ===============================
// RACE CONDITION
// ===============================

void simulasiRaceCondition() {
    cout << "\n========================================\n";
    cout << "          SIMULASI RACE CONDITION\n";
    cout << "========================================\n";

    int nilaiAwal = 0;
    int thread1 = nilaiAwal;
    int thread2 = nilaiAwal;

    thread1++;
    thread2++;
    nilaiAwal = thread1;

    cout << "\nTanpa sinkronisasi:\n";
    cout << "Thread 1 membaca nilai: 0\n";
    cout << "Thread 2 membaca nilai: 0\n";
    cout << "Thread 1 menulis nilai: 1\n";
    cout << "Thread 2 menulis nilai: 1\n";
    cout << "Nilai akhir counter: " << nilaiAwal << endl;
    cout << "Target seharusnya: 2\n";

    cout << "\nPenjelasan: Kedua thread membaca nilai yang sama.\n";
    cout << "Salah satu perubahan nilai tertimpa.\n";
}

// ===============================
// MUTEX
// ===============================

void tambahDenganMutex() {
    for (int i = 0; i < 100000; i++) {
        lock_guard<mutex> lock(mtx);
        counter++;
    }
}

void simulasiMutex() {
    cout << "\n========================================\n";
    cout << "             SIMULASI MUTEX\n";
    cout << "========================================\n";

    counter = 0;

    thread t1(tambahDenganMutex);
    thread t2(tambahDenganMutex);

    t1.join();
    t2.join();

    cout << "Jumlah thread: 2\n";
    cout << "Penambahan setiap thread: 100000\n";
    cout << "Nilai akhir counter: " << counter << endl;
    cout << "Target seharusnya: 200000\n";

    cout << "\nMutex mengunci bagian kritis agar\n";
    cout << "tidak diakses bersamaan oleh thread lain.\n";
}

// ===============================
// SEMAPHORE
// ===============================

void aksesResource(int id) {
    sem.acquire();

    {
        lock_guard<mutex> lock(coutMutex);
        cout << "Thread " << id
             << " sedang menggunakan resource.\n";
    }

    this_thread::sleep_for(chrono::seconds(2));

    {
        lock_guard<mutex> lock(coutMutex);
        cout << "Thread " << id
             << " selesai menggunakan resource.\n";
    }

    sem.release();
}

void simulasiSemaphore() {
    cout << "\n========================================\n";
    cout << "          SIMULASI SEMAPHORE\n";
    cout << "========================================\n";

    cout << "Jumlah thread: 5\n";
    cout << "Batas akses resource: 2 thread\n\n";

    vector<thread> threads;

    for (int i = 1; i <= 5; i++) {
        threads.emplace_back(aksesResource, i);
    }

    for (auto &t : threads) {
        t.join();
    }

    cout << "\nSemua thread telah selesai.\n";
    cout << "Semaphore membatasi akses maksimal 2 thread.\n";
}

// ===============================
// MENU PROCESS SYNCHRONIZATION
// ===============================

void processSynchronization() {
    int pilihan;

    do {
        cout << "\n========================================\n";
        cout << "       PROCESS SYNCHRONIZATION\n";
        cout << "========================================\n";
        cout << "1. Race Condition\n";
        cout << "2. Mutex\n";
        cout << "3. Semaphore\n";
        cout << "4. Producer-Consumer\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "========================================\n";
        cout << "Pilih menu: ";

        cin >> pilihan;

        switch (pilihan) {
            case 1:
                simulasiRaceCondition();
                break;

            case 2:
                simulasiMutex();
                break;

            case 3:
                simulasiSemaphore();
                break;

            case 4:
                cout << "\nSimulasi Producer-Consumer belum dibuat.\n";
                break;

            case 0:
                cout << "\nKembali ke Menu Utama...\n";
                break;

            default:
                cout << "\nPilihan tidak valid!\n";
        }

    } while (pilihan != 0);
}
