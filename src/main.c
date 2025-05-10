#include "F01_login.h"
#include "F02_registerPasien.h"
#include "F03_logout.h"
#include "F04_lupaPassword.h"
#include "F05_help.h"
#include "F06_S01_denahRumahSakit.h"
#include "F10_tambahDokter.h"
#include "F18_exit.h"
#include "typedef.h"

int main() {
    Session session;
    bool run = true;
    char opsi[MAX_OPSI];
    UserSet userSet;
    userSet.count = 0;
    RuanganList ruanganList;
    ruanganList.jumlahRuangan = 10;

    registerUser(&userSet, "nimonsslatte", "nimonatutgajah23", "Manager");
    session.isLoggedIn = false;
    while (run) {
        printf("************************************\n");
        printf("Selamat Datang di Rumah Sakit Nimons\n");
        printf("************************************\n");
        printf("Silakan memilih opsi, jika butuh bantuan untuk opsi ketik 'HELP'\n");
        printf("Opsi yang dipilih: ");
        scanf("%s", opsi);

        if (strcmp(opsi, "LOGIN") == 0) {
            F01_login(&userSet, &session);
        } else if (strcmp(opsi, "REGISTER_PASIEN") == 0) {
            F02_registerPasien(&userSet);
        } else if (strcmp(opsi, "LOGOUT") == 0) {
            F03_logout(&session);
        } else if (strcmp(opsi, "LUPA_PASSWORD") == 0) {
            F04_lupaPassword(&userSet);
        } else if (strcmp(opsi, "HELP") == 0) {
            F05_help(session);
        } else if (strcmp(opsi, "LIHAT_DENAH") == 0){
            S01_lihatDenah(ruanganList);
        } else if (strcmp(opsi, "LIHAT_RUANGAN") == 0) {
            S01_lihatRuangan(ruanganList);
        } else if (strcmp(opsi, "TAMBAH_DOKTER") == 0) {
            F10_tambahDokter(&userSet, session);
        } else if (strcmp(opsi, "ASSIGN_DOKTER") == 0) {
            F10_assignDokter(&userSet, &ruanganList);
        } else if (strcmp(opsi, "EXIT") == 0) {
            F18_exitProgram(&run);
        } else {
            printf("Opsi tidak dikenali. Silakan coba lagi.\n");
        }
    }

}
