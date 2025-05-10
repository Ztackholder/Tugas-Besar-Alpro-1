#include "denah-rumah-sakit.h"


void S01_lihatDenah(RuanganList ruanganList) {
    int i;

    for (i = 0; i < ruanganList.jumlahRuangan; i++) {
        printf("+-----");
    }
    printf("+\n");


    for (i = 0; i < ruanganList.jumlahRuangan; i++) {
        printf("| %3d ", i + 1);
    }
    printf("|\n");


    for (i = 0; i < ruanganList.jumlahRuangan; i++) {
        printf("+-----");
    }
    printf("+\n");
}


void S01_lihatRuangan(RuanganList ruanganList) {
    int idx;
    printf("Masukkan nomor ruangan yang ingin dilihat: ");
    scanf("%d", &idx);

    if (idx < 1 || idx > ruanganList.jumlahRuangan) {
        printf("Nomor ruangan tidak valid.\n");
        return;
    }

    Ruangan *r = &ruanganList.data[idx - 1];

    printf("\n--- Detail Ruangan %d ---\n", idx);
    printf("Kapasitas  : %d\n", MAKS_PASIEN);

    if (strlen(r->namaDokter) > 0) {
        printf("Dokter     : %s\n", r->namaDokter);
    } else {
        printf("Dokter     : -\n");
    }

    printf("Pasien di dalam ruangan:\n");

    if (r->jumlahPasien == 0) {
        printf("  Tidak ada pasien di dalam ruangan saat ini.\n");
    } else {
        for (int i = 0; i < r->jumlahPasien; i++) {
            printf("  %d. %s\n", i + 1, r->namaPasien[i]);
        }
    }

    printf("------------------------------\n");
}