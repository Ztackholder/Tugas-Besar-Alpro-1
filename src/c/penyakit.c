#include "penyakit.h"

// Array daftarPenyakit berisi data kriteria diagnosis untuk setiap penyakit.
// Setiap penyakit memiliki rentang nilai yang digunakan untuk diagnosis otomatis.
// Data terurut: nama penyakit, rentang suhu, tekanan darah, detak jantung, saturasi, gula darah, berat, tinggi, kolesterol, trombosit.
const Penyakit daftarPenyakit[JUMLAH_PENYAKIT] = {
    {
        // Influenza: suhu, tekanan, detak, saturasi, gula, berat, tinggi, kolesterol, trombosit
        "Influenza", 36.0, 38.5, 90, 120, 60, 80, 60, 100,
        95.0, 100.0, 70.0, 140.0, 45.0, 90.0,
        150, 185, 150, 240, 150, 450
    },
    {
        // Anemia
        "Anemia", 36.0, 37.0, 90, 120, 60, 80, 60, 100,
        95.0, 100.0, 70.0, 140.0, 45.0, 90.0,
        150, 185, 150, 240, 150, 450
    },
    {
        // COVID-19
        "COVID-19", 36.0, 39.0, 90, 130, 60, 85, 60, 120,
        90.0, 100.0, 70.0, 180.0, 45.0, 90.0,
        150, 185, 150, 240, 150, 450
    },
    {
        // Hipertensi
        "Hipertensi", 36.0, 37.5, 140, 180, 90, 120, 60, 100,
        90.0, 100.0, 70.0, 140.0, 45.0, 90.0,
        150, 185, 150, 240, 150, 450
    },
    {
        // Diabetes Mellitus
        "Diabetes Mellitus", 36.0, 37.5, 90, 140, 60, 90, 60, 100,
        90.0, 100.0, 126.0, 200.0, 45.0, 90.0,
        150, 185, 150, 240, 150, 450
    }
};