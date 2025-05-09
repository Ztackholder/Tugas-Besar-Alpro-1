#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "F18-Exit.h"

void F18_Exit() {
    char response;
    int inputValid = false;

    while (!inputValid) {
        printf("Apakah Anda mau melakukan penyimpanan file yang sudah diubah? (y/n) ");
        scanf(" %c", &response);

        if (response == 'y' || response == 'n') {
            inputValid = true;
            if (response == 'y') {
                printf("Tidak perlu diubah.\nKeluar dari program.\n");
            } else {
                printf("Keluar program.\n");
            }
            exit(0);
        } else {
            printf("Input tidak valid. Seharusnya input 'y' atau 'n'.\n");
        }
    }
}

// kode main
int main() {
    F18_Exit();
    return 0;
}
