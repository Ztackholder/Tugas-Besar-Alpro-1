#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "lihat-user.h"

// Comparator untuk ID menaik
int id_asc(const void *a, const void *b) {
    return ((User *)a)->id - ((User *)b)->id;
}

// Comparator untuk ID menurun
int id_desc(const void *a, const void *b) {
    return ((User *)b)->id - ((User *)a)->id;
}

// Comparator untuk nama menaik
int nama_asc(const void *a, const void *b) {
    return strcasecmp(((User *)a)->nama, ((User *)b)->nama);
}

// Comparator untuk nama menurun
int nama_desc(const void *a, const void *b) {
    return strcasecmp(((User *)b)->nama, ((User *)a)->nama);
}

// Tampilan seluruh user
void tampilkan_user(User users[], int n) {
    printf(">>> LIHAT_USER\n");
    printf("Urutkan berdasarkan?\n1. ID\n2. Nama\n>>> Pilihan: ");
    int kolom, urut;
    scanf("%d", &kolom);

    printf("Urutan sort?\n1. ASC (A-Z)\n2. DESC (Z-A)\n>>> Pilihan: ");
    scanf("%d", &urut);

    if (kolom == 1) {
        qsort(users, n, sizeof(User), urut == 1 ? id_asc : id_desc);
        printf("\nMenampilkan semua pengguna dengan ID terurut %s...\n", urut == 1 ? "ascending" : "descending");
    } else {
        qsort(users, n, sizeof(User), urut == 1 ? nama_asc : nama_desc);
        printf("\nMenampilkan semua pengguna dengan nama terurut %s...\n", urut == 1 ? "ascending" : "descending");
    }

    printf("ID | Nama     | Role   | Penyakit\n");
    for (int i = 0; i < n; ++i) {
        printf("%d | %-8s | %-6s | %s\n", users[i].id, users[i].nama, users[i].role, strlen(users[i].penyakit) ? users[i].penyakit : "-");
    }
}

// Tampilan lihat pasien
void tampilkan_pasien(User users[], int n) {
    User pasien[MAX_USERS];
    int count = 0;

    for (int i = 0; i < n; ++i) {
        if (strcmp(users[i].role, "Pasien") == 0) {
            pasien[count++] = users[i];
        }
    }

    printf(">>> LIHAT_PASIEN\nUrutkan berdasarkan?\n1. ID\n2. Nama\n>>> Pilihan: ");
    int kolom, urut;
    scanf("%d", &kolom);

    printf("Urutan sort?\n1. ASC (A-Z)\n2. DESC (Z-A)\n>>> Pilihan: ");
    scanf("%d", &urut);

    if (kolom == 1) {
        qsort(pasien, count, sizeof(User), urut == 1 ? id_asc : id_desc);
        printf("\nMenampilkan pasien dengan ID terurut %s...\n", urut == 1 ? "ascending" : "descending");
    } else {
        qsort(pasien, count, sizeof(User), urut == 1 ? nama_asc : nama_desc);
        printf("\nMenampilkan pasien dengan nama terurut %s...\n", urut == 1 ? "ascending" : "descending");
    }

    printf("ID | Nama     | Penyakit\n");
    for (int i = 0; i < count; ++i) {
        printf("%d | %-8s | %s\n", pasien[i].id, pasien[i].nama, pasien[i].penyakit);
    }
}

// Tampilan lihat dokter
void tampilkan_dokter(User users[], int n) {
    User dokter[MAX_USERS];
    int count = 0;

    for (int i = 0; i < n; ++i) {
        if (strcmp(users[i].role, "Dokter") == 0) {
            dokter[count++] = users[i];
        }
    }

    printf(">>> LIHAT_DOKTER\nUrutkan berdasarkan?\n1. ID\n2. Nama\n>>> Pilihan: ");
    int kolom, urut;
    scanf("%d", &kolom);

    printf("Urutan sort?\n1. ASC (A-Z)\n2. DESC (Z-A)\n>>> Pilihan: ");
    scanf("%d", &urut);

    if (kolom == 1) {
        qsort(dokter, count, sizeof(User), urut == 1 ? id_asc : id_desc);
        printf("\nMenampilkan dokter dengan ID terurut %s...\n", urut == 1 ? "ascending" : "descending");
    } else {
        qsort(dokter, count, sizeof(User), urut == 1 ? nama_asc : nama_desc);
        printf("\nMenampilkan dokter dengan nama terurut %s...\n", urut == 1 ? "ascending" : "descending");
    }

    printf("ID | Nama\n");
    for (int i = 0; i < count; ++i) {
        printf("%d | %s\n", dokter[i].id, dokter[i].nama);
    }
}
