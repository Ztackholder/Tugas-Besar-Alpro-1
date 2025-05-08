#ifndef HOSPITAL_H
#define HOSPITAL_H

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

int isUsernameTaken(UserSet *userSet, char *username);

void registerUser(UserSet *userSet, char *username, char *password, const char *role);

void F01_login(UserSet *userSet, Session *session);

void F02_registerPasien(UserSet *userSet);

void F03_logout(Session *session);

void runLengthEncode(const char *input, char *output);

void F04_lupaPassword(UserSet *userSet);

void F05_help(Session session);

void S01_lihatDenah(RuanganList *rl);
void S01_lihatRuangan(RuanganList *rl);

void F10_tambahDokter(UserSet *userSet, Session session);
void F10_assignDokter(UserSet *userSet, RuanganList *ruanganList);

void F18_exitProgram(bool *run);

#endif
