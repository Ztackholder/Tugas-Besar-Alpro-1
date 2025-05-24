#ifndef NGOBATIN_H
#define NGOBATIN_H

#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include "lihat-antrian.h"

#define MAX_NAMA_OBAT 50

typedef struct{
    int id;         //id obat
    char *nama_obat;
} Obat;

typedef struct{
    Obat *obat_id;
    Penyakit penyakit_id;
    int urutan_minum;
} Obat_Penyakit;

void Ngobatin (Ruangan *ruang);

#endif