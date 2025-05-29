#include "daftar-checkup.h"
#include "ruangan.h"
#include "boolean.h"
#include <stdio.h>
#include <string.h>

bool isPasienSudahDalamAntrian(DokterQueueMap *map, int jumlahDokter, char *namaPasien) {
    for (int i = 0; i < jumlahDokter; i++) {
        for (int j = map[i].antrian.head; j != map[i].antrian.tail; j = (j + 1) % MAX_ANTRIAN) {
            if (strcmp(map[i].antrian.namaPasien[j], namaPasien) == 0) {
                return true;
            }
        }
    }
    return false;
}

void inputDataMedis(User *pasien) {
    printf("Silakan masukkan data check-up Anda:\n");

    printf("Suhu Tubuh (Celcius): ");
    scanf("%f", &pasien->suhu);

    printf("Tekanan Darah (sistol/diastol, contoh 120 80): ");
    scanf("%d %d", &pasien->sistolik, &pasien->diastolik);

    printf("Detak Jantung (bpm): ");
    scanf("%d", &pasien->detakJantung);

    printf("Saturasi Oksigen (%%): ");
    scanf("%f", &pasien->saturasiOksigen);

    printf("Kadar Gula Darah (mg/dL): ");
    scanf("%d", &pasien->kadarGulaDarah);

    printf("Berat Badan (kg): ");
    scanf("%f", &pasien->beratBadan);

    printf("Tinggi Badan (cm): ");
    scanf("%d", &pasien->tinggiBadan);

    printf("Kadar Kolestrol (mg/dL): ");
    scanf("%d", &pasien->kolesterol);

    printf("Trombosit (ribu/µL): ");
    scanf("%d", &pasien->trombosit);
}

void tampilkanDaftarDokter(DokterQueueMap *map, int jumlahDokter) {
    printf("Berikut adalah daftar dokter yang tersedia:\n");
    for (int i = 0; i < jumlahDokter; i++) {
        int jumlahAntrian = (map[i].antrian.tail - map[i].antrian.head + MAX_ANTRIAN) % MAX_ANTRIAN;
        printf("%d. Dr. %s (Jumlah Antrian: %d)\n", i + 1, map[i].namaDokter, jumlahAntrian);
    }
}

int pilihDokter(int jumlahDokter) {
    int pilihan;
    do {
        printf("Pilih nomor dokter (1-%d): ", jumlahDokter);
        scanf("%d", &pilihan);
    } while (pilihan < 1 || pilihan > jumlahDokter);
    return pilihan - 1;
}

void masukkanKeAntrian(AntrianPasien *antrian, char *namaPasien) {
    int tail = antrian->tail;
    int nextTail = (tail + 1) % MAX_ANTRIAN;

    if (nextTail == antrian->head) {
        printf("Antrian penuh! Tidak dapat mendaftar.\n");
        return;
    }

    strcpy(antrian->namaPasien[tail], namaPasien);
    antrian->tail = nextTail;
}

Ruangan* cariRuanganDenganDokter(RuanganList *ruanganList, const char *namaDokter) {
    for (int i = 0; i < ruanganList->jumlahRuangan; i++) {
        if (strcmp(ruanganList->data[i].dokter, namaDokter) == 0) {
            return &ruanganList->data[i];
        }
    }
    return NULL;
}

void F14_daftarCheckUp(Session *session, UserSet *userSet, DokterQueueMap *map, int jumlahDokter, RuanganList *ruanganList) {
    if (!session->isLoggedIn || strcmp(session->currentUser.role, "Pasien") != 0) {
        printf("Hanya pasien yang bisa mendaftar check-up.\n");
        return;
    }

    if (isPasienSudahDalamAntrian(map, jumlahDokter, session->currentUser.username)) {
        printf("Anda sudah terdaftar dalam antrian check-up!\n");
        printf("Silakan selesaikan check-up yang sudah terdaftar terlebih dahulu.\n");
        return;
    }

    for (int i = 0; i < userSet->count; i++) {
        if (userSet->data[i].id == session->currentUser.id) {
            inputDataMedis(&userSet->data[i]);
            break;
        }
    }

    int daftarDokterValid[jumlahDokter];
    int jumlahDokterValid = 0;
    printf("Berikut adalah daftar dokter yang tersedia:\n");
    for (int i = 0; i < jumlahDokter; i++) {
        Ruangan *ruanganDokter = cariRuanganDenganDokter(ruanganList, map[i].namaDokter);
        if (ruanganDokter != NULL && strcmp(ruanganDokter->dokter, "") != 0) {
            int jumlahAntrian = (map[i].antrian.tail - map[i].antrian.head + MAX_ANTRIAN) % MAX_ANTRIAN;
            printf("%d. Dr. %s (Jumlah Antrian: %d, Kapasitas Ruangan: %d, Di Ruangan: %d)\n", 
                jumlahDokterValid + 1, 
                map[i].namaDokter, 
                jumlahAntrian, 
                ruanganDokter->kapasitas, 
                ruanganDokter->jumlahPasienDalamRuangan);
            daftarDokterValid[jumlahDokterValid++] = i;
        }
    }

    if (jumlahDokterValid == 0) {
        printf("Belum ada dokter yang diassign ke ruangan!\n");
        return;
    }

    int pilihan;
    do {
        printf("Pilih nomor dokter (1-%d): ", jumlahDokterValid);
        scanf("%d", &pilihan);
    } while (pilihan < 1 || pilihan > jumlahDokterValid);
    int indexDokter = daftarDokterValid[pilihan - 1];

    Ruangan *ruanganDokter = cariRuanganDenganDokter(ruanganList, map[indexDokter].namaDokter);

    if (ruanganDokter != NULL && ruanganDokter->jumlahPasienDalamRuangan < ruanganDokter->kapasitas) {
        strcpy(ruanganDokter->pasienDalamRuangan[ruanganDokter->jumlahPasienDalamRuangan].nama, session->currentUser.username);
        ruanganDokter->jumlahPasienDalamRuangan++;
        printf("\nPendaftaran check-up berhasil!\nAnda langsung masuk ke ruangan Dr. %s.\n", map[indexDokter].namaDokter);
    } else {
        masukkanKeAntrian(&map[indexDokter].antrian, session->currentUser.username);
        int posisi = (map[indexDokter].antrian.tail - map[indexDokter].antrian.head + MAX_ANTRIAN) % MAX_ANTRIAN;
        printf("\nPendaftaran check-up berhasil!\n");
        printf("Anda terdaftar pada antrian Dr. %s.\n", map[indexDokter].namaDokter);
        printf("Posisi antrian Anda: %d\n", posisi);
    }

    if (ruanganDokter != NULL) {
        while (ruanganDokter->jumlahPasienDalamRuangan < ruanganDokter->kapasitas && map[indexDokter].antrian.head != map[indexDokter].antrian.tail) {
            strcpy(
                ruanganDokter->pasienDalamRuangan[ruanganDokter->jumlahPasienDalamRuangan].nama,
                map[indexDokter].antrian.namaPasien[map[indexDokter].antrian.head]
            );
            ruanganDokter->jumlahPasienDalamRuangan++;
            map[indexDokter].antrian.head = (map[indexDokter].antrian.head + 1) % MAX_ANTRIAN;
        }
    }
}
