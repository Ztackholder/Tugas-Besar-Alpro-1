#include <stdio.h>
#include <string.h>
#include "cari-user.h"

int binarySearchByID(UserSet *userSet, int id) {
    int left = 0, right = userSet->count - 1;
    while (left <= right) {
        int mid = (left + right) / 2;
        if (userSet->data[mid].id == id)
            return mid;
        else if (userSet->data[mid].id < id)
            left = mid + 1;
        else
            right = mid - 1;
    }
    return -1;
}

int sequentialSearchByName(UserSet *userSet, char *name) {
    for (int i = 0; i < userSet->count; i++) {
        if (strcmp(userSet->data[i].nama, name) == 0)
            return i;
    }
    return -1;
}

void printUser(User *user) {
    printf("ID | Nama     | Role    | Penyakit\n");
    printf("%d | %s | %s | %s\n", user->id, user->nama, user->role, user->penyakit[0] ? user->penyakit : "-");
}

void cariUser(UserSet *userSet) {
    printf("Cari berdasarkan?\n1. ID\n2. Nama\n>>> Pilihan: ");
    int pilihan;
    scanf("%d", &pilihan);
    if (pilihan == 1) {
        int id;
        printf(">>> Masukkan nomor ID user: ");
        scanf("%d", &id);
        int idx = binarySearchByID(userSet, id);
        if (idx != -1) {
            printf("Menampilkan pengguna dengan nomor ID %d...\n", id);
            printUser(&userSet->data[idx]);
        } else {
            printf("Tidak ditemukan pengguna dengan ID %d!\n", id);
        }
    } else {
        char nama[100];
        printf(">>> Masukkan nama user: ");
        scanf(" %[^\n]", nama);
        int idx = sequentialSearchByName(userSet, nama);
        if (idx != -1) {
            printf("Menampilkan pengguna dengan nama %s...\n", nama);
            printUser(&userSet->data[idx]);
        } else {
            printf("Tidak ditemukan pengguna dengan nama %s!\n", nama);
        }
    }
}

void cariPasien(UserSet *userSet) {
    printf("Cari berdasarkan?\n1. ID\n2. Nama\n3. Penyakit\n>>> Pilihan: ");
    int pilihan;
    scanf("%d", &pilihan);
    if (pilihan == 3) {
        char penyakit[100];
        printf(">>> Masukkan nama penyakit: ");
        scanf(" %[^\n]", penyakit);

        User filtered[MAX_USERS];
        int filteredCount = 0;

        for (int i = 0; i < userSet->count; i++) {
            if (strcmp(userSet->data[i].role, "Pasien") == 0 &&
                strcmp(userSet->data[i].penyakit, penyakit) == 0) {
                filtered[filteredCount++] = userSet->data[i];
            }
        }

        if (filteredCount == 0) {
            printf("Tidak ditemukan pasien dengan penyakit %s!\n", penyakit);
            return;
        }

        printf("Urutkan berdasarkan?\n1. ID\n2. Nama\n>>> Pilihan: ");
        int sortKey;
        scanf("%d", &sortKey);
        printf("Urutan sort ID?\n1. ASC (A-Z)\n2. DESC (Z-A)\n>>> Pilihan: ");
        int order;
        scanf("%d", &order);

        // bubble sort untuk 
        for (int i = 0; i < filteredCount - 1; i++) {
            for (int j = 0; j < filteredCount - i - 1; j++) {
                int cmp = 0;
                if (sortKey == 1) {
                    cmp = filtered[j].id - filtered[j + 1].id;
                } else {
                    cmp = strcmp(filtered[j].nama, filtered[j + 1].nama);
                }
                if ((order == 1 && cmp > 0) || (order == 2 && cmp < 0)) {
                    User temp = filtered[j];
                    filtered[j] = filtered[j + 1];
                    filtered[j + 1] = temp;
                }
            }
        }

        printf("Menampilkan pasien dengan penyakit %s...\n", penyakit);
        printf("ID | Nama     | Penyakit\n");
        for (int i = 0; i < filteredCount; i++) {
            printf("%d | %s | %s\n", filtered[i].id, filtered[i].nama, filtered[i].penyakit);
        }

    } else {
        // Reuse cariUser untuk ID atau Nama
        cariUser(userSet);
    }
}

void cariDokter(UserSet *userSet) {
    printf("Cari berdasarkan?\n1. ID\n2. Nama\n>>> Pilihan: ");
    int pilihan;
    scanf("%d", &pilihan);
    if (pilihan == 1) {
        int id;
        printf(">>> Masukkan nomor ID dokter: ");
        scanf("%d", &id);
        for (int i = 0; i < userSet->count; i++) {
            if (userSet->data[i].id == id && strcmp(userSet->data[i].role, "Dokter") == 0) {
                printf("Menampilkan dokter dengan ID %d...\n", id);
                printf("ID | Nama\n%d | %s\n", userSet->data[i].id, userSet->data[i].nama);
                return;
            }
        }
        printf("Tidak ditemukan dokter dengan ID %d!\n", id);
    } else {
        char nama[100];
        printf(">>> Masukkan nama dokter: ");
        scanf(" %[^\n]", nama);
        for (int i = 0; i < userSet->count; i++) {
            if (strcmp(userSet->data[i].nama, nama) == 0 && strcmp(userSet->data[i].role, "Dokter") == 0) {
                printf("Menampilkan dokter dengan nama %s...\n", nama);
                printf("ID | Nama\n%d | %s\n", userSet->data[i].id, userSet->data[i].nama);
                return;
            }
        }
        printf("Tidak ditemukan dokter dengan nama %s!\n", nama);
    }
}
