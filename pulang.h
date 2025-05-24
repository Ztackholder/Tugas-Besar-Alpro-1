#ifndef PULANG_H
#define PULANG_H

#include <stdio.h>
#include <stdbool.h>

#define MAX_OBAT 10

typedef struct{
    char nama[50];
    int urutan_minum;
} Obat;


typedef struct{
    bool sudah_diagnosis;
    bool obat_habis;
    Obat obat_diberikan[MAX_OBAT];
    Obat obat_dikonsumsi[MAX_OBAT];
    int jumlah_obat;
} Pasien;

void Pulang();

#endif