#include <iostream>
#include "process_synchronization.h"
#include "deadlock_management.h"
#include "main_memory.h"
#include "virtual_memory.h"
#include "mass_storage.h"
#include "file_system.h"

using namespace std;

void tampilkanMenu() {
    cout << "\n========================================\n";
    cout << " OPERATING SYSTEM RESOURCE MANAGEMENT\n";
    cout << "              SIMULATOR\n";
    cout << "========================================\n";
    cout << "1. Process Synchronization\n";
    cout << "2. Deadlock Management\n";
    cout << "3. Main Memory Management\n";
    cout << "4. Virtual Memory Management\n";
    cout << "5. Mass Storage Management\n";
    cout << "6. File System Management\n";
    cout << "0. Exit\n";
    cout << "========================================\n";
    cout << "Pilih menu: ";
}

int main() {
    int pilihan;

    do {
        tampilkanMenu();
        cin >> pilihan;

        switch (pilihan) {
            case 1:
                processSynchronization();
                break;

            case 2:
                deadlockManagement();
                break;

            case 3:
                mainMemoryManagement();
                break;

            case 4:
                virtualMemoryManagement();
                break;

            case 5:
                massStorageManagement();
                break;

            case 6:
                fileSystemManagement();
                break;

            case 0:
                cout << "\nProgram selesai.\n";
                break;

            default:
                cout << "\nPilihan tidak valid!\n";
        }

    } while (pilihan != 0);

    return 0;
}
