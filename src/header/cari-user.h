#ifndef CARI_USER_H
#define CARI_USER_H

#include "boolean.h"

#define MAX_USERS 100

typedef struct {
    int id;
    char nama[100];
    char role[20];     // untuk role "Dokter" atau "Pasien"
    char penyakit[100]; // Kosong kalau Dokter
} User;

typedef struct {
    User data[MAX_USERS];
    int count;
} UserSet;

int binarySearchByID(UserSet *userSet, int id);              // Mengembalikan indeks atau -1 jika tidak ditemukan
int sequentialSearchByName(UserSet *userSet, char *name);    // Mengembalikan indeks atau -1 jika tidak ditemukan

void cariUser(UserSet *userSet);
void cariPasien(UserSet *userSet);
void cariDokter(UserSet *userSet);

#endif
