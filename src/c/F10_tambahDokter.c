#include "F10_tambahDokter.h"

bool isUsernameTaken(UserSet *userSet, char *username) {
    for (int i = 0; i < userSet->count; i++) {
        if (strcasecmp(userSet->data[i].username, username) == 0) {
            return true;
        }
    }
    return false;
}

void registerUser(UserSet *userSet, char *username, char *password, char *role) {
    strcpy(userSet->data[userSet->count].username, username);
    strcpy(userSet->data[userSet->count].password, password);
    strcpy(userSet->data[userSet->count].role, role);
    userSet->count++;
}

void F10_tambahDokter(UserSet *userSet, Session session) {
    if (!session.isLoggedIn || strcmp(session.currentUser.role, "Manager") != 0) {
        printf("Anda tidak memiliki izin untuk menjalankan perintah ini.\n");
        return;
    }

    if (userSet->count >= CAPACITY) {
        printf("Jumlah maksimal user telah tercapai.\n");
        return;
    }

    char username[MAX_USERNAME], password[MAX_PASSWORD];

    printf("Username: ");
    scanf("%s", username);

    if (isUsernameTaken(userSet, username)) {
        printf("Username telah digunakan. Silakan coba lagi.\n");
        return;
    }

    printf("Password: ");
    scanf("%s", password);

    registerUser(userSet, username, password, "Dokter");

    printf("Dokter %s berhasil ditambahkan!\n", username);
}

void F10_assignDokter(UserSet *userSet, RuanganList *ruanganList) {
    char username[MAX_USERNAME];
    int nomorRuangan;
    int idxDokter = -1;

    printf("Username: ");
    scanf("%s", username);
    printf("Ruangan: ");
    scanf("%d", &nomorRuangan);

    int i = 0;
    while (i < userSet->count && idxDokter == -1) {
        if (strcmp(userSet->data[i].username, username) == 0 &&
            strcmp(userSet->data[i].role, "Dokter") == 0) {
            idxDokter = i;
        }
        i++;
    }

    if (idxDokter == -1) {
        printf("Dokter dengan username %s tidak ditemukan!\n", username);
        return;
    }

    nomorRuangan--;

    if (nomorRuangan < 0 || nomorRuangan >= ruanganList->jumlahRuangan) {
        printf("Nomor ruangan di luar jangkauan!\n");
        return;
    }

    int ruanganDokter = -1;
    i = 0;
    while (i < ruanganList->jumlahRuangan && ruanganDokter == -1) {
        if (strcmp(ruanganList->data[i].namaDokter, username) == 0) {
            ruanganDokter = i;
        }
        i++;
    }

    bool ruanganKosong = strcmp(ruanganList->data[nomorRuangan].namaDokter, "") == 0;

    if (ruanganKosong && ruanganDokter == -1) {
        strcpy(ruanganList->data[nomorRuangan].namaDokter, username);
        printf("Dokter %s berhasil diassign ke ruangan %d!\n", username, nomorRuangan + 1);
    } else if (!ruanganKosong && ruanganDokter == -1) {
        printf("Dokter %s sudah menempati ruangan %d!\n", ruanganList->data[nomorRuangan].namaDokter, nomorRuangan + 1);
        printf("Silakan cari ruangan lain untuk dokter %s.\n", username);
    } else if (ruanganKosong && ruanganDokter != -1) {
        printf("Dokter %s sudah diassign ke ruangan %d!\n", username, ruanganDokter + 1);
    } else {
        printf("Dokter %s sudah menempati ruangan %d!\n", username, ruanganDokter + 1);
        printf("Ruangan %d juga sudah ditempati dokter %s!\n", nomorRuangan + 1, ruanganList->data[nomorRuangan].namaDokter);
    }
}
