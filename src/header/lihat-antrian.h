#ifndef LIHAT_ANTRIAN_H
#define LIHAT_ANTRIAN_H

#include <stdio.h>
#include <stdbool.h>

#define MAKS_RUANGAN 8
#define MAKS_PASIEN 100

typedef struct {
    char nama[50];
} Pasien;

typedef struct {
    int id;
    int kapasitas;
    char dokter[50];
    int jumlahPasienDalamRuangan;
    Pasien pasienDalamRuangan[MAKS_PASIEN];
    int jumlahAntrian;
    Pasien antrian[MAKS_PASIEN];
    bool adaDokter;
} Ruangan;

// Menampilkan seluruh ruangan yang ada dokter
void lihatSemuaAntrian(Ruangan ruang[], int jumlahRuang);

#endif
