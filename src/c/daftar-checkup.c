#include "daftar-checkup.h"
#include "ruangan.h"
#include "boolean.h"
#include <stdio.h>
#include <string.h>

// Mengecek apakah pasien sudah terdaftar dalam antrian check-up dokter manapun
bool isPasienSudahDalamAntrian(DokterQueueMap *map, int jumlahDokter, char *namaPasien) {
    for (int i = 0; i < jumlahDokter; i++) {
        // Loop semua pasien di antrian dokter (circular queue)
        for (int j = map[i].antrian.head; j != map[i].antrian.tail; j = (j + 1) % MAX_ANTRIAN) {
            if (strcmp(map[i].antrian.namaPasien[j], namaPasien) == 0) {
                return true; // Ketemu, return true
            }
        }
    }
    return false; // Tidak ditemukan di antrian manapun
}

// Mengecek apakah pasien sudah ada di salah satu ruangan dokter
bool isPasienSudahDalamRuangan(RuanganList *ruanganList, char *namaPasien) {
    for (int i = 0; i < ruanganList->jumlahRuangan; i++) {
        Ruangan *r = &ruanganList->data[i];
        for (int j = 0; j < r->jumlahPasienDalamRuangan; j++) {
            if (strcmp(r->pasienDalamRuangan[j].nama, namaPasien) == 0) {
                return true; // Ketemu di ruangan
            }
        }
    }
    return false; // Tidak ditemukan di ruangan manapun
}

// Input data medis pasien dengan validasi tiap input (loop sampai valid)
void inputDataMedis(User *pasien) {
    printf("Silakan masukkan data check-up Anda:\n");

    // Validasi suhu tubuh
    do {
        printf("Suhu Tubuh (Celcius): ");
        scanf("%f", &pasien->suhu);
        if (pasien->suhu < 35 || pasien->suhu > 40) {
            printf("Suhu tubuh harus pada rentang 35-40!\n");
        }
    } while (pasien->suhu < 35 || pasien->suhu > 40);

    // Validasi tekanan darah
    do {
        printf("Tekanan Darah (sistol/diastol, contoh 120 80): ");
        scanf("%d %d", &pasien->sistolik, &pasien->diastolik);
        if (pasien->sistolik < 90 || pasien->sistolik > 200) {
            printf("Sistolik harus pada rentang 90-200!\n");
        }
        if (pasien->diastolik < 60 || pasien->diastolik > 120) {
            printf("Diastolik harus pada rentang 60-120!\n");
        }
    } while (pasien->sistolik < 90 || pasien->sistolik > 200 || pasien->diastolik < 60 || pasien->diastolik > 120);

    // Validasi detak jantung
    do {
        printf("Detak Jantung (bpm): ");
        scanf("%d", &pasien->detakJantung);
        if (pasien->detakJantung < 60 || pasien->detakJantung > 120) {
            printf("Detak jantung harus pada rentang 60-120!\n");
        }
    } while (pasien->detakJantung < 60 || pasien->detakJantung > 120);

    // Validasi saturasi oksigen
    do {
        printf("Saturasi Oksigen (%%): ");
        scanf("%f", &pasien->saturasiOksigen);
        if (pasien->saturasiOksigen < 90 || pasien->saturasiOksigen > 100) {
            printf("Saturasi oksigen harus pada rentang 90-100!\n");
        }
    } while (pasien->saturasiOksigen < 90 || pasien->saturasiOksigen > 100);

    // Validasi gula darah
    do {
        printf("Kadar Gula Darah (mg/dL): ");
        scanf("%d", &pasien->kadarGulaDarah);
        if (pasien->kadarGulaDarah < 70 || pasien->kadarGulaDarah > 200) {
            printf("Kadar gula darah harus pada rentang 70-200!\n");
        }
    } while (pasien->kadarGulaDarah < 70 || pasien->kadarGulaDarah > 200);

    // Validasi berat badan
    do {
        printf("Berat Badan (kg): ");
        scanf("%f", &pasien->beratBadan);
        if (pasien->beratBadan < 45 || pasien->beratBadan > 90) {
            printf("Berat badan harus pada rentang 45-90!\n");
        }
    } while (pasien->beratBadan < 45 || pasien->beratBadan > 90);

    // Validasi tinggi badan
    do {
        printf("Tinggi Badan (cm): ");
        scanf("%d", &pasien->tinggiBadan);
        if (pasien->tinggiBadan < 150 || pasien->tinggiBadan > 185) {
            printf("Tinggi badan harus pada rentang 150-185!\n");
        }
    } while (pasien->tinggiBadan < 150 || pasien->tinggiBadan > 185);

    // Validasi kolesterol
    do {
        printf("Kadar Kolestrol (mg/dL): ");
        scanf("%d", &pasien->kolesterol);
        if (pasien->kolesterol < 150 || pasien->kolesterol > 240) {
            printf("Kadar kolesterol harus pada rentang 150-240!\n");
        }
    } while (pasien->kolesterol < 150 || pasien->kolesterol > 240);

    // Validasi trombosit
    do {
        printf("Trombosit (ribu/µL): ");
        scanf("%d", &pasien->trombosit);
        if (pasien->trombosit < 150 || pasien->trombosit > 450) {
            printf("Trombosit harus pada rentang 150-450!\n");
        }
    } while (pasien->trombosit < 150 || pasien->trombosit > 450);
}

// Menampilkan daftar dokter beserta jumlah antrian pasiennya
void tampilkanDaftarDokter(DokterQueueMap *map, int jumlahDokter) {
    printf("Berikut adalah daftar dokter yang tersedia:\n");
    for (int i = 0; i < jumlahDokter; i++) {
        // Hitung jumlah antrian dokter (circular queue)
        int jumlahAntrian = (map[i].antrian.tail - map[i].antrian.head + MAX_ANTRIAN) % MAX_ANTRIAN;
        printf("%d. Dr. %s (Jumlah Antrian: %d)\n", i + 1, map[i].namaDokter, jumlahAntrian);
    }
}

// Meminta user memilih nomor dokter yang valid
int pilihDokter(int jumlahDokter) {
    int pilihan;
    do {
        printf("Pilih nomor dokter (1-%d): ", jumlahDokter);
        scanf("%d", &pilihan);
    } while (pilihan < 1 || pilihan > jumlahDokter);
    return pilihan - 1; // Index array mulai dari 0
}

// Memasukkan pasien ke antrian dokter (implementasi circular queue)
void masukkanKeAntrian(AntrianPasien *antrian, char *namaPasien) {
    int tail = antrian->tail;
    int nextTail = (tail + 1) % MAX_ANTRIAN;

    // Jika nextTail sama dengan head, berarti queue penuh
    if (nextTail == antrian->head) {
        printf("Antrian penuh! Tidak dapat mendaftar.\n");
        return;
    }

    strcpy(antrian->namaPasien[tail], namaPasien);
    antrian->tail = nextTail; // Geser tail ke posisi berikutnya
}

// Mencari pointer ruangan yang diisi oleh dokter tertentu
Ruangan* cariRuanganDenganDokter(RuanganList *ruanganList, const char *namaDokter) {
    for (int i = 0; i < ruanganList->jumlahRuangan; i++) {
        if (strcmp(ruanganList->data[i].dokter, namaDokter) == 0) {
            return &ruanganList->data[i];
        }
    }
    return NULL;
}

// Fungsi utama fitur F14: Daftar check-up pasien
void F14_daftarCheckUp(Session *session, UserSet *userSet, DokterQueueMap *map, int jumlahDokter, RuanganList *ruanganList) {
    // Hanya boleh diakses oleh user yang sudah login sebagai pasien
    if (!session->isLoggedIn || strcmp(session->currentUser.role, "Pasien") != 0) {
        printf("Hanya pasien yang bisa mendaftar check-up.\n");
        return;
    }

    // Cek apakah pasien sudah dalam antrian atau sudah di ruangan (tidak boleh daftar dua kali)
    if (isPasienSudahDalamAntrian(map, jumlahDokter, session->currentUser.username) ||
        isPasienSudahDalamRuangan(ruanganList, session->currentUser.username)) {
        printf("Anda sudah terdaftar dalam antrian check-up!\n");
        printf("Silakan selesaikan check-up yang sudah terdaftar terlebih dahulu.\n");
        return;
    }

    // Input data medis jika belum ada data check-up, jika sudah, langsung ke pemilihan dokter
    for (int i = 0; i < userSet->count; i++) {
        if (userSet->data[i].id == session->currentUser.id) {
            if (userSet->data[i].suhu < 35 || userSet->data[i].suhu > 40) {
                inputDataMedis(&userSet->data[i]);
            } else {
                printf("Data check-up Anda sudah ada, langsung ke pemilihan dokter.\n");
            }
            break;
        }
    }

    // Menampilkan daftar dokter yang sudah di-assign ke ruangan
    int daftarDokterValid[jumlahDokter];
    int jumlahDokterValid = 0;
    printf("Berikut adalah daftar dokter yang tersedia:\n");
    for (int i = 0; i < jumlahDokter; i++) {
        Ruangan *ruanganDokterLoop = cariRuanganDenganDokter(ruanganList, map[i].namaDokter);
        if (ruanganDokterLoop != NULL && strcmp(ruanganDokterLoop->dokter, "") != 0) {
            // Hitung jumlah antrian dokter
            int jumlahAntrian = (map[i].antrian.tail - map[i].antrian.head + MAX_ANTRIAN) % MAX_ANTRIAN;
            int aura = 0;
            // Cari nilai aura dari userSet
            for (int j = 0; j < userSet->count; j++) {
                if (strcmp(userSet->data[j].username, map[i].namaDokter) == 0) {
                    aura = userSet->data[j].aura;
                    break;
                }
            }
            printf("%d. Dr. %s (Jumlah Antrian: %d, Kapasitas Ruangan: %d, Di Ruangan: %d) - Aura %d\n", 
                jumlahDokterValid + 1, 
                map[i].namaDokter, 
                jumlahAntrian, 
                ruanganDokterLoop->kapasitas, 
                ruanganDokterLoop->jumlahPasienDalamRuangan,
                aura);
            daftarDokterValid[jumlahDokterValid++] = i;
        }
    }

    // Jika tidak ada dokter yang di-assign ke ruangan, tidak bisa daftar
    if (jumlahDokterValid == 0) {
        printf("Belum ada dokter yang diassign ke ruangan!\n");
        return;
    }

    // Meminta input pilihan dokter dari user
    int pilihan;
    do {
        printf("Pilih nomor dokter (1-%d): ", jumlahDokterValid);
        scanf("%d", &pilihan);
    } while (pilihan < 1 || pilihan > jumlahDokterValid);
    int indexDokter = daftarDokterValid[pilihan - 1];

    Ruangan *ruanganDokter = cariRuanganDenganDokter(ruanganList, map[indexDokter].namaDokter);

    // Jika ruangan masih muat, pasien langsung masuk ruangan
    if (ruanganDokter != NULL && ruanganDokter->jumlahPasienDalamRuangan < ruanganDokter->kapasitas) {
        strcpy(ruanganDokter->pasienDalamRuangan[ruanganDokter->jumlahPasienDalamRuangan].nama, session->currentUser.username);
        ruanganDokter->jumlahPasienDalamRuangan++;
        printf("\nPendaftaran check-up berhasil!\nAnda langsung masuk ke ruangan Dr. %s.\n", map[indexDokter].namaDokter);
    } else {
        // Jika ruangan penuh, pasien masuk ke antrian
        masukkanKeAntrian(&map[indexDokter].antrian, session->currentUser.username);
        int posisi = (map[indexDokter].antrian.tail - map[indexDokter].antrian.head + MAX_ANTRIAN) % MAX_ANTRIAN;
        printf("\nPendaftaran check-up berhasil!\n");
        printf("Anda terdaftar pada antrian Dr. %s.\n", map[indexDokter].namaDokter);
        printf("Posisi antrian Anda: %d\n", posisi);
    }

    // Proses: jika setelah pasien masuk, ruangan masih muat dan antrian masih ada, 
    // otomatis tarik pasien berikutnya dari antrian masuk ke ruangan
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