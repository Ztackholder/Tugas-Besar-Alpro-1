#ifndef OBAT_H
#define OBAT_H

#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_OBAT 100
#define MAX_NAMA 100

typedef struct {
    char namaObat[MAX_NAMA];
} Obat;

typedef struct {
    Obat data[MAX_OBAT];
    int jumlah;
} InventoryObat;

typedef struct {
    Obat data[MAX_OBAT];
    int top;
} StackObat;

typedef struct {
    char namaPenyakit[MAX_NAMA];
    char daftarObat[5][MAX_NAMA]; // max 5 obat per penyakit
    int jumlahObat;
} PenyakitObatMap;

#endif
