#include "lihat-antrian.h"
#include <string.h>

void lihatSemuaAntrian(Ruangan ruang[], int jumlahRuang) {

    printf(">>> LIHAT_SEMUA_ANTRIAN\n\n");
    printf("+");
    for (int i = 0; i < jumlahRuang; i++) {
        printf("----+");
    }
    printf("\n|");
    for (int i = 0; i < jumlahRuang; i++) {
        printf(" %d |", ruang[i].id);
    }
    printf("\n+");
    for (int i = 0; i < jumlahRuang; i++) {
        printf("----+");
    }
    printf("\n");

    for (int i = 0; i < jumlahRuang; i++) {
        if (!ruang[i].adaDokter) {
            continue; 
        }

        printf("\n============ %d ============\n", ruang[i].id);
        printf("Kapasitas : %d\n", ruang[i].kapasitas);
        printf("Dokter    : %s\n", ruang[i].dokter);

        printf("Pasien di dalam ruangan:\n");
        if (ruang[i].jumlahPasienDalamRuangan == 0) {
            printf("  Tidak ada pasien di dalam ruangan saat ini.\n");
        } else {
            for (int j = 0; j < ruang[i].jumlahPasienDalamRuangan; j++) {
                printf("  %d. %s\n", j + 1, ruang[i].pasienDalamRuangan[j].nama);
            }
        }

        printf("Pasien di antrian:\n");
        if (ruang[i].jumlahAntrian == 0) {
            printf("  Tidak ada pasien di antrian saat ini.\n");
        } else {
            for (int j = 0; j < ruang[i].jumlahAntrian; j++) {
                printf("  %d. %s\n", j + 1, ruang[i].antrian[j].nama);
            }
        }
    }
}
