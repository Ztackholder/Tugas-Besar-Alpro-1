#include <stdio.h>
#include <string.h>
#include "cari-user.h"

#define CAPACITY 100

// Fungsi pembanding untuk sorting user berdasarkan ID secara ascending (naik)
int compareByIDAsc(const void *a, const void *b) {
    return ((User *)a)->id - ((User *)b)->id;
}

// Fungsi pencarian binary search berdasarkan ID pada array userSet
int binarySearchByID(UserSet *userSet, int id) {
    // Pastikan data sudah terurut sebelum pencarian binary search
    qsort(userSet->data, userSet->count, sizeof(User), compareByIDAsc);
    int left = 0, right = userSet->count - 1;
    while (left <= right) {
        int mid = (left + right) / 2;
        if (userSet->data[mid].id == id)
            return mid; // Ditemukan, return index
        else if (userSet->data[mid].id < id)
            left = mid + 1;
        else
            right = mid - 1;
    }
    return -1; // Tidak ditemukan
}

// Fungsi pencarian user secara sequential/linear berdasarkan nama
int sequentialSearchByName(UserSet *userSet, char *name) {
    for (int i = 0; i < userSet->count; i++) {
        if (strcmp(userSet->data[i].username, name) == 0)
            return i; // Ditemukan, return index
    }
    return -1; // Tidak ditemukan
}

// Menampilkan header tabel user (untuk keperluan output tabular)
static void printUserTableHeader() {
    printf("ID  | %-12s | %-10s | %-20s\n", "Nama", "Role", "Penyakit");
    printf("----|--------------|------------|----------------------\n");
}
// Menampilkan satu baris user dalam format tabel
static void printUserRow(const User *user) {
    printf("%-3d | %-12s | %-10s | %-20s\n", user->id, user->username, user->role, user->penyakit[0] ? user->penyakit : "-");
}

// Fitur F08: Cari user (khusus Manager), bisa berdasarkan ID atau nama
void F08_cariUser(UserSet *userSet, Session session) {
    if (strcmp(session.currentUser.role, "Manager") != 0) {
        printf("Anda tidak memiliki akses untuk ini!\n");
        return;
    }
    printf("Cari berdasarkan?\n1. ID\n2. Nama\n>>> Pilihan: ");
    int pilihan;
    scanf("%d", &pilihan);
    if (pilihan == 1) {
        // Pencarian user berdasarkan ID
        int id;
        printf(">>> Masukkan nomor ID user: ");
        scanf("%d", &id);
        int idx = binarySearchByID(userSet, id);
        if (idx != -1) {
            printf("Menampilkan pengguna dengan nomor ID %d...\n", id);
            printUserTableHeader();
            printUserRow(&userSet->data[idx]);
        } else {
            printf("Tidak ditemukan pengguna dengan ID %d!\n", id);
        }
    } else {
        // Pencarian user berdasarkan nama
        char nama[100];
        printf(">>> Masukkan nama user: ");
        scanf(" %[^\n]", nama);
        int idx = sequentialSearchByName(userSet, nama);
        if (idx != -1) {
            printf("Menampilkan pengguna dengan nama %s...\n", nama);
            printUserTableHeader();
            printUserRow(&userSet->data[idx]);
        } else {
            printf("Tidak ditemukan pengguna dengan nama %s!\n", nama);
        }
    }
}

// Fitur F08: Cari pasien (khusus Manager), bisa berdasarkan ID, nama, atau penyakit
void F08_cariPasien(UserSet *userSet, Session session) {
    if (strcmp(session.currentUser.role, "Manager") != 0) {
        printf("Anda tidak memiliki akses untuk ini!\n");
        return;
    }
    printf("Cari berdasarkan?\n1. ID\n2. Nama\n3. Penyakit\n>>> Pilihan: ");
    int pilihan;
    scanf("%d", &pilihan);
    if (pilihan == 3) {
        // Cari pasien berdasarkan penyakit
        char penyakit[100];
        printf(">>> Masukkan nama penyakit: ");
        scanf(" %[^\n]", penyakit);

        User filtered[CAPACITY]; // Array sementara untuk pasien yang sesuai
        int filteredCount = 0;

        // Filter semua pasien dengan penyakit tersebut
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

        // Pilih cara sort/filter hasil (by ID atau Nama, ASC/DESC)
        printf("Urutkan berdasarkan?\n1. ID\n2. Nama\n>>> Pilihan: ");
        int sortKey;
        scanf("%d", &sortKey);
        printf("Urutan sort?\n1. ASC (A-Z/0-9)\n2. DESC (Z-A/9-0)\n>>> Pilihan: ");
        int order;
        scanf("%d", &order);

        // Bubble sort hasil filter sesuai key & order yang dipilih user
        for (int i = 0; i < filteredCount - 1; i++) {
            for (int j = 0; j < filteredCount - i - 1; j++) {
                int cmp = 0;
                if (sortKey == 1) {
                    cmp = filtered[j].id - filtered[j + 1].id;
                } else {
                    cmp = strcmp(filtered[j].username, filtered[j + 1].username);
                }
                // Tukar posisi jika tidak sesuai urutan yang dipilih user
                if ((order == 1 && cmp > 0) || (order == 2 && cmp < 0)) {
                    User temp = filtered[j];
                    filtered[j] = filtered[j + 1];
                    filtered[j + 1] = temp;
                }
            }
        }

        printf("Menampilkan pasien dengan penyakit %s...\n", penyakit);
        printUserTableHeader();
        for (int i = 0; i < filteredCount; i++) {
            printUserRow(&filtered[i]);
        }

    } else if (pilihan == 1) {
        // Cari pasien berdasarkan ID
        int id;
        printf(">>> Masukkan nomor ID user: ");
        scanf("%d", &id);
        int idx = binarySearchByID(userSet, id);
        if (idx != -1 && strcmp(userSet->data[idx].role, "Pasien") == 0) {
            printf("Menampilkan pasien dengan nomor ID %d...\n", id);
            printUserTableHeader();
            printUserRow(&userSet->data[idx]);
        } else {
            printf("Tidak ditemukan pasien dengan ID %d!\n", id);
        }
    } else {
        // Cari pasien berdasarkan nama
        char nama[100];
        printf(">>> Masukkan nama user: ");
        scanf(" %[^\n]", nama);
        int found = 0;
        printUserTableHeader();
        for (int i = 0; i < userSet->count; i++) {
            if (strcmp(userSet->data[i].role, "Pasien") == 0 &&
                strcmp(userSet->data[i].username, nama) == 0) {
                printUserRow(&userSet->data[i]);
                found = 1;
            }
        }
        if (!found) {
            printf("Tidak ditemukan pasien dengan nama %s!\n", nama);
        }
    }
}

// Fitur F08: Cari dokter (khusus Manager), bisa berdasarkan ID atau nama
void F08_cariDokter(UserSet *userSet, Session session) {
    if (strcmp(session.currentUser.role, "Manager") != 0) {
        printf("Anda tidak memiliki akses untuk ini!\n");
        return;
    }
    printf("Cari berdasarkan?\n1. ID\n2. Nama\n>>> Pilihan: ");
    int pilihan;
    scanf("%d", &pilihan);
    if (pilihan == 1) {
        // Cari dokter berdasarkan ID
        int id;
        printf(">>> Masukkan nomor ID dokter: ");
        scanf("%d", &id);
        int found = 0;
        printUserTableHeader();
        for (int i = 0; i < userSet->count; i++) {
            if (userSet->data[i].id == id && strcmp(userSet->data[i].role, "Dokter") == 0) {
                printUserRow(&userSet->data[i]);
                found = 1;
            }
        }
        if (!found) {
            printf("Tidak ditemukan dokter dengan ID %d!\n", id);
        }
    } else {
        // Cari dokter berdasarkan nama
        char nama[100];
        printf(">>> Masukkan nama dokter: ");
        scanf(" %[^\n]", nama);
        int found = 0;
        for (int i = 0; i < userSet->count; i++) {
            if (strcmp(userSet->data[i].username, nama) == 0 && strcmp(userSet->data[i].role, "Dokter") == 0) {
                printUserTableHeader();
                printUserRow(&userSet->data[i]);
                found = 1;
            }
        }
        if (!found) {
            printf("Tidak ditemukan dokter dengan nama %s!\n", nama);
        }
    }
}
