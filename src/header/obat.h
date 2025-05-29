#ifndef OBAT_H
#define OBAT_H

#include <stdio.h>
#include <string.h>
#include "user.h"
#include "ruangan.h"

#define MAX_OBAT_PER_PENYAKIT 10
#define MAX_OBAT 50
#define MAX_INVENTORY 20
#define MAX_PERUT 20
#define NAMA_OBAT_LEN 50

// Mapping penyakit ke daftar obat
typedef struct {
    char penyakit[50];
    int jumlahObat;
    char daftarObat[MAX_OBAT_PER_PENYAKIT][NAMA_OBAT_LEN];
} PenyakitObatMap;

// Inventory pasien
typedef struct {
    int jumlah;
    char namaObat[MAX_INVENTORY][NAMA_OBAT_LEN];
} InventoryObat;

// Stack perut pasien
typedef struct {
    int top;
    char namaObat[MAX_PERUT][NAMA_OBAT_LEN];
} StackPerut;

// F12 - NGOBATIN
void F12_ngobatin(RuanganList *ruanganList, UserSet *userSet, PenyakitObatMap *peta, int jumlahPenyakit, InventoryObat *inventorySet, Session session);

// F16 - MINUM_OBAT
void F16_minumObat(InventoryObat *inventory, StackPerut *perut);

// F17 - PENAWAR
void F17_penawar(StackPerut *perut, InventoryObat *inventory);

#endif
