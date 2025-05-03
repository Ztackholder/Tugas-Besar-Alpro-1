#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include "hospital.h"

int isUsernameTaken(UserSet *userSet, char *username) {
    for (int i = 0; i < userSet->count; i++) {
        if (strcasecmp(userSet->data[i].username, username) == 0) {
            return 1;
        }
    }
    return 0;
}

void registerUser(UserSet *userSet, char *username, char *password, const char *role) {
    strcpy(userSet->data[userSet->count].username, username);
    strcpy(userSet->data[userSet->count].password, password);
    strcpy(userSet->data[userSet->count].role, role);
    userSet->count++;
}

void F10_tambahDokter(UserSet *userSet, Session session) {
    if (!session.isLoggedIn || strcmp(session.currentUser.role, "manager") != 0) {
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

    registerUser(userSet, username, password, "dokter");

    printf("Dokter %s berhasil ditambahkan!\n", username);
}
