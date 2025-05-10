#ifndef TYPEDEF_H
#define TYPEDEF_H

#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>


#define MAX_USERNAME 50
#define MAX_PASSWORD 50
#define MAX_ROLE     20
#define MAX_NAMA     100
#define MAKS_PASIEN  3
#define MAKS_RUANGAN 100
#define CAPACITY     100
#define MAX_OPSI     100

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

#endif
