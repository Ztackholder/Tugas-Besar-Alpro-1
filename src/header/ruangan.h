#ifndef RUANGAN_H
#define RUANGAN_H

#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_NAMA 100
#define MAKS_PASIEN 3
#define MAKS_RUANGAN 100

typedef struct {
    char namaDokter[MAX_NAMA];
    char namaPasien[MAKS_PASIEN][MAX_NAMA];
    int jumlahPasien;
} Ruangan;

typedef struct {
    Ruangan data[MAKS_RUANGAN];
    int jumlahRuangan;
} RuanganList;

#endif
