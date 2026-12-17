#include <iostream>
#include <thread>
#include <mutex>
#include <semaphore>
#include <vector>
#include <queue>
#include <chrono>
#include <atomic>

using namespace std;

mutex mtx;
counting_semaphore<2> sem(2);

int counter = 0;

// RACE CONDITION (ILUSTRASI LOST UPDATE)
void raceCondition() {
    cout << "\n=== RACE CONDITION ===\n";

    int nilai = 0;
    int hasil1 = nilai;
    int hasil2 = nilai;

    cout << "Thread 1 membaca: " << hasil1 << endl;
    cout << "Thread 2 membaca: " << hasil2 << endl;

    nilai = hasil1 + 1;
    cout << "Thread 1 menulis: " << nilai << endl;

    nilai = hasil2 + 1;
    cout << "Thread 2 menulis: " << nilai << endl;

    cout << "Nilai akhir: " << nilai << endl;
    cout << "Target seharusnya: 2\n";
}

// MUTEX
void tambahMutex() {
    for (int i = 0; i < 100000; i++) {
        lock_guard<mutex> lock(mtx);
        counter++;
    }
}

void mutexSimulation() {
    cout << "\n=== MUTEX ===\n";

    counter = 0;

    thread t1(tambahMutex);
    thread t2(tambahMutex);

    t1.join();
    t2.join();

    cout << "Nilai akhir counter: " << counter << endl;
    cout << "Target: 200000\n";
}

// SEMAPHORE
void aktivitasSemaphore(int id) {
    sem.acquire();

    cout << "Thread " << id << " masuk critical section\n";
    this_thread::sleep_for(chrono::milliseconds(500));
    cout << "Thread " << id << " keluar critical section\n";

    sem.release();
}

void semaphoreSimulation() {
    cout << "\n=== SEMAPHORE ===\n";

    vector<thread> threads;

    for (int i = 1; i <= 5; i++) {
        threads.emplace_back(aktivitasSemaphore, i);
    }

    for (auto &t : threads) {
        t.join();
    }

    cout << "Semaphore selesai.\n";
}

// PRODUCER CONSUMER
const int KAPASITAS = 5;

queue<int> buffer;
mutex bufferMutex;

counting_semaphore<KAPASITAS> slotKosong(KAPASITAS);
counting_semaphore<KAPASITAS> slotTerisi(0);

void producer() {
    for (int i = 1; i <= 5; i++) {
        slotKosong.acquire();

        {
            lock_guard<mutex> lock(bufferMutex);
            buffer.push(i);
            cout << "Producer menghasilkan data: " << i << endl;
        }

        slotTerisi.release();

        this_thread::sleep_for(chrono::milliseconds(200));
    }
}

void consumer() {
    for (int i = 1; i <= 5; i++) {
        slotTerisi.acquire();

        {
            lock_guard<mutex> lock(bufferMutex);

            int data = buffer.front();
            buffer.pop();

            cout << "Consumer mengambil data: " << data << endl;
        }

        slotKosong.release();

        this_thread::sleep_for(chrono::milliseconds(300));
    }
}

void producerConsumer() {
    cout << "\n=== PRODUCER CONSUMER ===\n";
    cout << "Kapasitas buffer: " << KAPASITAS << endl;

    thread p(producer);
    thread c(consumer);

    p.join();
    c.join();

    cout << "Producer-Consumer selesai.\n";
    cout << "Sisa data dalam buffer: " << buffer.size() << endl;
}

// MENU UTAMA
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
        cout << "Pilih menu: ";

        cin >> pilihan;

        switch (pilihan) {
            case 1:
                raceCondition();
                break;

            case 2:
                mutexSimulation();
                break;

            case 3:
                semaphoreSimulation();
                break;

            case 4:
                producerConsumer();
                break;

            case 0:
                cout << "Kembali ke menu utama...\n";
                break;

            default:
                cout << "Pilihan tidak valid!\n";
        }

    } while (pilihan != 0);
}