#include <atomic>
#include <chrono>
#include <iostream>
#include <mutex>
#include <queue>
#include <semaphore>
#include <shared_mutex>
#include <thread>
#include <vector>
#include "input.h"
#include "process_synchronization.h"

using namespace std;

static mutex cetak;   // agar output antar thread tidak bercampur

static void log(const string& teks) {
    lock_guard<mutex> l(cetak);
    cout << teks << endl;
}

static void jeda(int ms) { this_thread::sleep_for(chrono::milliseconds(ms)); }

// Race condition (pakaiMutex = false) dan mutex (pakaiMutex = true)
static void simulasiCounter(bool pakaiMutex) {
    cout << (pakaiMutex ? "\n=== MUTEX ===\n" : "\n=== RACE CONDITION ===\n");
    int n = inputAngka("Jumlah thread: ", 2, 10);
    int awal = inputAngka("Nilai awal counter: ", 0);
    int ulang = inputAngka("Jumlah penambahan per thread: ", 1, 20);

    // baca dan tulis sengaja dipisah supaya lost update bisa terlihat
    atomic<int> counter(awal);
    mutex m;
    vector<thread> t;

    for (int id = 1; id <= n; id++) {
        t.emplace_back([&, id] {
            for (int i = 0; i < ulang; i++) {
                unique_lock<mutex> kunci(m, defer_lock);
                if (pakaiMutex) kunci.lock();
                int baca = counter.load();
                jeda(5);
                counter.store(baca + 1);
                log("Thread " + to_string(id) + ": baca " + to_string(baca) +
                    ", tulis " + to_string(baca + 1));
            }
        });
    }
    for (auto& x : t) x.join();

    cout << "Nilai akhir : " << counter.load() << "\nSeharusnya  : " << awal + n * ulang << endl;
    if (counter.load() != awal + n * ulang) cout << "Terjadi LOST UPDATE (race condition).\n";
}

static void semaphoreSimulation() {
    cout << "\n=== SEMAPHORE ===\n";
    int resource = inputAngka("Jumlah resource: ", 1, 10);
    int n = inputAngka("Jumlah thread: ", 1, 20);
    counting_semaphore<> sem(resource);
    int dipakai = 0;   // dilindungi mutex cetak
    vector<thread> t;

    for (int id = 1; id <= n; id++) {
        t.emplace_back([&, id] {
            log("Thread " + to_string(id) + ": wait()");
            sem.acquire();
            {
                lock_guard<mutex> l(cetak);
                cout << "Thread " << id << ": masuk, resource dipakai "
                     << ++dipakai << "/" << resource << endl;
            }
            jeda(300);
            {
                lock_guard<mutex> l(cetak);
                --dipakai;
                cout << "Thread " << id << ": signal(), resource dipakai "
                     << dipakai << "/" << resource << endl;
            }
            sem.release();
        });
    }
    for (auto& x : t) x.join();
}

static void producerConsumer() {
    cout << "\n=== PRODUCER CONSUMER ===\n";
    int kapasitas = inputAngka("Kapasitas buffer: ", 1, 20);
    int jumlah = inputAngka("Jumlah data yang diproduksi: ", 1, 50);
    queue<int> buffer;
    mutex m;
    counting_semaphore<> kosong(kapasitas), terisi(0);

    thread p([&] {
        for (int i = 1; i <= jumlah; i++) {
            kosong.acquire();
            {
                lock_guard<mutex> l(m);
                buffer.push(i);
                log("Producer menambah " + to_string(i) + " | isi buffer " +
                    to_string(buffer.size()) + "/" + to_string(kapasitas));
            }
            terisi.release();
            jeda(100);
        }
    });
    thread c([&] {
        for (int i = 1; i <= jumlah; i++) {
            terisi.acquire();
            {
                lock_guard<mutex> l(m);
                int data = buffer.front();
                buffer.pop();
                log("Consumer mengambil " + to_string(data) + " | isi buffer " +
                    to_string(buffer.size()) + "/" + to_string(kapasitas));
            }
            kosong.release();
            jeda(250);
        }
    });
    p.join();
    c.join();
    cout << "Selesai. Sisa data: " << buffer.size() << endl;
}

static void readersWriters() {
    cout << "\n=== READERS-WRITERS ===\n";
    int nr = inputAngka("Jumlah reader: ", 1, 10);
    int nw = inputAngka("Jumlah writer: ", 1, 5);
    shared_mutex rw;   // banyak reader boleh bersamaan, writer eksklusif
    int data = 0;
    vector<thread> t;

    auto reader = [&](int id) {
        shared_lock<shared_mutex> l(rw);
        log("Reader " + to_string(id) + " mulai membaca data = " + to_string(data));
        jeda(200);
        log("Reader " + to_string(id) + " selesai");
    };
    auto writer = [&](int id) {
        unique_lock<shared_mutex> l(rw);
        log("Writer " + to_string(id) + " mulai menulis (eksklusif)");
        jeda(200);
        data++;
        log("Writer " + to_string(id) + " selesai, data = " + to_string(data));
    };
    for (int i = 1; i <= max(nr, nw); i++) {
        if (i <= nr) t.emplace_back(reader, i);
        if (i <= nw) t.emplace_back(writer, i);
    }
    for (auto& x : t) x.join();
    cout << "Nilai akhir data: " << data << endl;
}

void processSynchronization() {
    int pilihan;
    do {
        cout << "\n=== PROCESS SYNCHRONIZATION ===\n"
             << "1. Race Condition\n2. Mutex\n3. Semaphore\n4. Producer-Consumer\n"
             << "5. Readers-Writers\n0. Kembali ke Menu Utama\n";
        pilihan = inputAngka("Pilih menu: ", 0, 5);
        switch (pilihan) {
            case 1: simulasiCounter(false); break;
            case 2: simulasiCounter(true); break;
            case 3: semaphoreSimulation(); break;
            case 4: producerConsumer(); break;
            case 5: readersWriters(); break;
        }
    } while (pilihan != 0);
}
