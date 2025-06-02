#include "antrian-saya.h"
#include <stdio.h>
#include <string.h>

// Fungsi untuk menampilkan status antrian check-up pasien yang sedang login
void F15_antrian(Session session, RuanganList *ruanganList, DokterQueueMap *map, int jumlahDokter) {
    // Cek apakah user sudah login dan perannya adalah Pasien
    if (!session.isLoggedIn || strcmp(session.currentUser.role, "Pasien") != 0) {
        printf("Hanya pasien yang dapat melihat status antrian check-up.\n");
        return;
    }

    // Ambil nama pasien dari sesi login saat ini
    char *namaPasien = session.currentUser.username;

    // Cek apakah pasien sudah berada di dalam ruangan dokter
    for (int i = 0; i < ruanganList->jumlahRuangan; i++) {
        Ruangan *r = &ruanganList->data[i];
        for (int j = 0; j < r->jumlahPasienDalamRuangan; j++) {
            // Bandingkan nama pasien pada ruangan dengan user yang sedang login
            if (strcmp(r->pasienDalamRuangan[j].nama, namaPasien) == 0) {
                printf("\nAnda sedang berada di dalam ruangan dokter!\n");
                return;
            }
        }
    }

    // Jika belum di ruangan, cek apakah pasien ada di salah satu antrian dokter
    for (int i = 0; i < jumlahDokter; i++) {
        AntrianPasien *antrian = &map[i].antrian;
        // Hitung jumlah pasien dalam antrian (dengan mempertimbangkan circular queue)
        int totalPasien = (antrian->tail - antrian->head + MAX_ANTRIAN) % MAX_ANTRIAN;

        // Loop semua posisi di antrian dokter ini
        for (int offset = 0; offset < totalPasien; offset++) {
            int idx = (antrian->head + offset) % MAX_ANTRIAN;
            // Jika nama pasien ditemukan di antrian ini
            if (strcmp(antrian->namaPasien[idx], namaPasien) == 0) {
                char ruanganLabel[16] = "-";
                // Cari id ruangan yang ditempati dokter ini (jika ada)
                for (int k = 0; k < ruanganList->jumlahRuangan; k++) {
                    if (strcmp(ruanganList->data[k].dokter, map[i].namaDokter) == 0) {
                        snprintf(ruanganLabel, sizeof(ruanganLabel), "%d", ruanganList->data[k].id);
                        break;
                    }
                }
                // Tampilkan status antrian untuk pasien
                printf("\nStatus antrian Anda:\n");
                printf("Dokter: Dr. %s\n", map[i].namaDokter);
                printf("Ruangan: %s\n", ruanganLabel);
                printf("Posisi antrian: %d dari %d\n", offset + 1, totalPasien);
                return;
            }
        }
    }

    // Jika pasien tidak ditemukan di antrian maupun ruangan manapun
    printf("\nAnda belum terdaftar dalam antrian check-up!\n");
    printf("Silakan daftar terlebih dahulu dengan command DAFTAR_CHECKUP.\n");
}
