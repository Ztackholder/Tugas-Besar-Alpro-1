#include "denah-rumah-sakit.h"
#include "antrian.h"

// Menampilkan denah rumah sakit: baris berisi nomor semua ruangan
void S01_lihatDenah(RuanganList ruanganList) {
    int i;
    // Print garis atas tabel denah
    for (i = 0; i < ruanganList.jumlahRuangan; i++) {
        printf("+-----");
    }
    printf("+\n");

    // Print nomor tiap ruangan dalam kotak denah
    for (i = 0; i < ruanganList.jumlahRuangan; i++) {
        int no = i + 1;
        if (no < 10)
            printf("|  %d  ", no);      // Untuk 1 digit agar rata tengah
        else
            printf("| %2d  ", no);      // Untuk 2 digit tetap rata
    }
    printf("|\n");

    // Print garis bawah tabel denah
    for (i = 0; i < ruanganList.jumlahRuangan; i++) {
        printf("+-----");
    }
    printf("+\n");
}

// Menampilkan detail 1 ruangan berdasarkan nomor yang dipilih user
void S01_lihatRuangan(RuanganList *ruanganList) {
    int idx;
    printf("Masukkan nomor ruangan yang ingin dilihat: ");
    scanf("%d", &idx);

    // Validasi input: jika diluar rentang ruangan, tidak lakukan apapun
    if (idx < 1 || idx > ruanganList->jumlahRuangan) {
        printf("Nomor ruangan yang ingin anda lihat tidak valid! (mohon memilih ruangan dari 1-%d)\n", ruanganList->jumlahRuangan);
        return;
    }

    // Ambil pointer ke ruangan yang dipilih
    Ruangan *r = &ruanganList->data[idx - 1];

    printf("\n--- Detail Ruangan %d ---\n", idx);
    printf("Kapasitas  : %d\n", MAKS_PASIEN);

    // Tampilkan nama dokter jika sudah ada, jika tidak tampilkan '-'
    if (strcmp(r->dokter, "") != 0) {
        printf("Dokter     : %s\n", r->dokter);
    } else {
        printf("Dokter     : -\n");
    }

    printf("Pasien di dalam ruangan:\n");

    // Jika belum ada dokter sama sekali di ruangan ini
    if (strcmp(r->dokter, "") == 0) {
        printf("  Tidak ada dokter terdaftar untuk ruangan ini.\n");
    }
    // Jika dokter ada tapi belum ada pasien
    else if (r->jumlahPasienDalamRuangan == 0) {
        printf("  Tidak ada pasien di dalam ruangan saat ini.\n");
    }
    // Jika ada pasien dalam ruangan, print semua
    else {
        for (int i = 0; i < r->jumlahPasienDalamRuangan; i++) {
            printf("  %d. %s\n", i + 1, r->pasienDalamRuangan[i].nama);
        }
    }

    printf("------------------------------\n");
}
