#ifndef INPUT_H
#define INPUT_H
#include <cstdlib>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

// Meminta angka bulat dalam rentang [minimum, maksimum]; diulang sampai benar.
inline int inputAngka(const std::string& pesan, int minimum = 0, int maksimum = 1000000) {
    std::string baris;
    while (true) {
        std::cout << pesan;
        if (!(std::cin >> baris)) std::exit(0);   // input ditutup (Ctrl+D)
        try {
            size_t pos = 0;
            int nilai = std::stoi(baris, &pos);
            if (pos == baris.size() && nilai >= minimum && nilai <= maksimum) return nilai;
        } catch (...) {}
        std::cout << "Input tidak valid! Masukkan angka " << minimum << " sampai " << maksimum << ".\n";
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

inline std::vector<int> inputVektor(const std::string& label, int n, int minimum = 0, int maksimum = 1000000) {
    std::vector<int> v(n);
    for (int i = 0; i < n; i++)
        v[i] = inputAngka(label + std::to_string(i) + ": ", minimum, maksimum);
    return v;
}
#endif
