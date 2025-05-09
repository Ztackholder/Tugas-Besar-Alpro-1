#ifndef F10_TAMBAHDOKTER_H
#define F10_TAMBAHDOKTER_H

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#define MAX_OPSI 20
#define MAX_USERNAME 50
#define MAX_PASSWORD 50
#define MAX_ROLE 10
#define CAPACITY 100
#define MAX_NAMA 50
#define MAKS_PASIEN 3
#define MAKS_RUANGAN 100

typedef struct {
    char username[MAX_USERNAME];
    char password[MAX_PASSWORD];
    char role[MAX_ROLE];
} User;

typedef struct {
    User data[CAPACITY];
    int count;
} UserSet;

typedef struct {
    bool isLoggedIn;
    User currentUser;
} Session;

typedef struct {
    char namaDokter[MAX_NAMA];
    char namaPasien[MAKS_PASIEN][MAX_NAMA];
    int jumlahPasien;
} Ruangan;

typedef struct {
    Ruangan data[MAKS_RUANGAN];
    int jumlahRuangan;
} RuanganList;

// Mendaftarkan user baru ke userSet
// I.S. userSet terdefinisi, username unik
// F.S. Menambahkan user baru ke dalam userSet
void registerUser(UserSet *userSet, char *username, char *password, char *role);

// Mengecek apakah suatu username sudah digunakan
// I.S. userSet dan username terdefinisi
// F.S. Mengembalikan true jika username sudah ada, false jika belum
bool isUsernameTaken(UserSet *userSet, char *username);

// Menambahkan dokter baru oleh Manager
// I.S. session harus login sebagai Manager, userSet terdefinisi
// F.S. Dokter baru ditambahkan ke dalam userSet jika username unik
void F10_tambahDokter(UserSet *userSet, Session session);

// Meng-assign dokter ke ruangan tertentu (jika belum memiliki ruangan)
// I.S. userSet dan ruanganList terdefinisi
// F.S. Dokter diassign ke ruangan jika belum ditempati dan belum punya ruangan
void F10_assignDokter(UserSet *userSet, RuanganList *ruanganList);

#endif