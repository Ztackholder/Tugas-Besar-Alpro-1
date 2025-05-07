#include <stdio.h>
#include <stdlib.h>

void F18_Exit() {
    char response;
    int inputValid = 0;

    while (!inputValid) {
        printf("Apakah Anda mau melakukan penyimpanan file yang sudah diubah? (y/n) ");
        scanf(" %c", &response);

        if (response == 'y' || response == 'n') {
            inputValid = 1;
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

int main() {
    F18_Exit();
    return 0;
}
