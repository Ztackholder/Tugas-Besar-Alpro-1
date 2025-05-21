#include "login.h"
#include "register-pasien.h"
#include "logout.h"
#include "lupa-password.h"
#include "help.h"
#include "denah-rumah-sakit.h"
#include "tambah-dokter.h"
#include "exit.h"
#include "user.h"
#include "ruangan.h"
#include "obat.h"
#include "antrian.h"
#include "utils.h"

#define MAX_OPSI 50

void lanjutkanProgram(char *opsi) {
    printf("Apakah anda ingin melanjutkan program? jika iya ketik opsi lain selain 'EXIT': ");
    scanf("%s", opsi);
}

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
    printf("************************************\n");
    printf("Selamat Datang di Rumah Sakit Nimons\n");
    printf("************************************\n");
    printf("Silakan memilih opsi, jika butuh bantuan untuk opsi ketik 'HELP'\n");
    printf("Opsi yang dipilih: ");
    scanf("%s", opsi);
    while (run) {
        if (strcmp(opsi, "LOGIN") == 0) {
            F01_login(&userSet, &session);
            lanjutkanProgram(opsi);
        } else if (strcmp(opsi, "REGISTER_PASIEN") == 0) {
            F02_registerPasien(&userSet);
            lanjutkanProgram(opsi);
        } else if (strcmp(opsi, "LOGOUT") == 0) {
            F03_logout(&session);
            lanjutkanProgram(opsi);
        } else if (strcmp(opsi, "LUPA_PASSWORD") == 0) {
            F04_lupaPassword(&userSet);
            lanjutkanProgram(opsi);
        } else if (strcmp(opsi, "HELP") == 0) {
            F05_help(session);
            lanjutkanProgram(opsi);
        } else if (strcmp(opsi, "LIHAT_DENAH") == 0){
            S01_lihatDenah(ruanganList);
            lanjutkanProgram(opsi);
        } else if (strcmp(opsi, "LIHAT_RUANGAN") == 0) {
            S01_lihatRuangan(ruanganList);
            lanjutkanProgram(opsi);
        } else if (strcmp(opsi, "TAMBAH_DOKTER") == 0) {
            F10_tambahDokter(&userSet, session);
            lanjutkanProgram(opsi);
        } else if (strcmp(opsi, "ASSIGN_DOKTER") == 0) {
            F10_assignDokter(&userSet, &ruanganList);
            lanjutkanProgram(opsi);
        } else if (strcmp(opsi, "EXIT") == 0) {
            F18_exitProgram(&run);
        } else {
            printf("Opsi tidak dikenali. Silakan coba lagi.\n");
            lanjutkanProgram(opsi);
        }
    }

}
