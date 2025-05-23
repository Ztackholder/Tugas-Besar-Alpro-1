#ifndef LIHAT_USER_H
#define LIHAT_USER_H

#define MAX_USERS 100
#define MAX_NAME 50
#define MAX_ROLE 10
#define MAX_PENYAKIT 50

typedef struct {
    int id;
    char nama[MAX_NAME];
    char role[MAX_ROLE];        // untuk "Dokter" atau "Pasien"
    char penyakit[MAX_PENYAKIT];// Kosong kalau Dokter
} User;


int id_asc(const void *a, const void *b);
int id_desc(const void *a, const void *b);
int nama_asc(const void *a, const void *b);
int nama_desc(const void *a, const void *b);


void tampilkan_user(User users[], int n);
void tampilkan_pasien(User users[], int n);
void tampilkan_dokter(User users[], int n);

#endif