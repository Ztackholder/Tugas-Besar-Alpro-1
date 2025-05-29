#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <strings.h>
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
    return strcasecmp(((User *)a)->username, ((User *)b)->username);
}

// Comparator untuk nama menurun
int nama_desc(const void *a, const void *b) {
    return strcasecmp(((User *)b)->username, ((User *)a)->username);
}

// Tampilan seluruh user
void F07_lihatUser(User users[], int n, Session session) {
    if (strcmp(session.currentUser.role, "Manager") != 0) {
        printf("Anda tidak memiliki akses untuk ini!\n");
        return;
    }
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
        printf("%d | %-8s | %-6s | %s\n", users[i].id, users[i].username, users[i].role, strlen(users[i].penyakit) ? users[i].penyakit : "-");
    }
}

// Tampilan lihat pasien
void F07_lihatPasien(User users[], int n, Session session) {
    if (strcmp(session.currentUser.role, "Manager") != 0) {
        printf("Anda tidak memiliki akses untuk ini!\n");
        return;
    }
    User pasien[CAPACITY];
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
        printf("%d | %-8s | %s\n", pasien[i].id, pasien[i].username, pasien[i].penyakit);
    }
}

// Tampilan lihat dokter
void F07_lihatDokter(User users[], int n, Session session) {
    if (strcmp(session.currentUser.role, "Manager") != 0) {
        printf("Anda tidak memiliki akses untuk ini!\n");
        return;
    }
    User dokter[CAPACITY];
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
        printf("%d | %s\n", dokter[i].id, dokter[i].username);
    }
}
