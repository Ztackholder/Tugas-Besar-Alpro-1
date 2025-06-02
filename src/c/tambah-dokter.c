#include "tambah-dokter.h"
#include "utils.h"

// F10_tambahDokter
// Fitur Manager menambah akun Dokter baru ke UserSet
void F10_tambahDokter(UserSet *userSet, Session session) {
    // Hanya Manager yang boleh menambah dokter
    if (!session.isLoggedIn || strcmp(session.currentUser.role, "Manager") != 0) {
        printf("Anda tidak memiliki izin untuk menjalankan perintah ini.\n");
        return;
    }

    // Cek kapasitas user
    if (userSet->count >= CAPACITY) {
        printf("Jumlah maksimal user telah tercapai.\n");
        return;
    }

    char username[MAX_USERNAME], password[MAX_PASSWORD];

    // Input username dan password dokter baru
    printf("Username: ");
    scanf("%s", username);
    printf("Password: ");
    scanf("%s", password);

    // Validasi username unik
    if (isUsernameTaken(userSet, username)) {
        printf("Username telah digunakan. Silakan coba lagi.\n");
        return;
    }

    // Generate id baru untuk dokter
    int id = userSet->data[userSet->count-1].id + 1;

    // Register dokter baru (role "Dokter", penyakit "-")
    registerUser(userSet, id, username, password, "Dokter", "-");

    printf("Dokter %s berhasil ditambahkan!\n", username);
}

// F10_assignDokter
// Assign seorang dokter ke sebuah ruangan rumah sakit
void F10_assignDokter(UserSet *userSet, RuanganList *ruanganList) {
    char username[MAX_USERNAME];
    int nomorRuangan;
    int idxDokter = -1;

    // Input username dokter dan nomor ruangan tujuan
    printf("Username: ");
    scanf("%s", username);
    printf("Ruangan: ");
    scanf("%d", &nomorRuangan);
    nomorRuangan--;

    // Cari index dokter di UserSet
    for (int i = 0; i < userSet->count; i++) {
        if (strcmp(userSet->data[i].username, username) == 0 &&
            strcmp(userSet->data[i].role, "Dokter") == 0) {
            idxDokter = i;
            break;
        }
    }

    // Jika dokter tidak ditemukan
    if (idxDokter == -1) {
        printf("Dokter dengan username %s tidak ditemukan!\n", username);
        return;
    }

    // Validasi nomor ruangan
    if (nomorRuangan < 0 || nomorRuangan >= ruanganList->jumlahRuangan) {
        printf("Nomor ruangan di luar jangkauan!\n");
        return;
    }

    // Cek apakah dokter sudah diassign ke ruangan lain
    for (int i = 0; i < ruanganList->jumlahRuangan; i++) {
        if (strcmp(ruanganList->data[i].dokter, username) == 0) {
            printf("Dokter %s sudah diassign ke ruangan %d!\n", username, i + 1);
            return;
        }
    }

    // Cek apakah ruangan sudah ditempati dokter lain
    if (strcmp(ruanganList->data[nomorRuangan].dokter, "") != 0) {
        printf("Ruangan %d sudah ditempati oleh dokter %s!\n", nomorRuangan + 1, ruanganList->data[nomorRuangan].dokter);
        return;
    }

    // Assign dokter ke ruangan
    strcpy(ruanganList->data[nomorRuangan].dokter, username);
    ruanganList->data[nomorRuangan].kapasitas = 3;
    printf("Dokter %s berhasil diassign ke ruangan %d!\n", username, nomorRuangan + 1);
}
