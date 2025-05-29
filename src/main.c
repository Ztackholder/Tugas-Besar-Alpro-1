#include "login.h"
#include "register-pasien.h"
#include "logout.h"
#include "lupa-password.h"
#include "help.h"
#include "denah-rumah-sakit.h"
#include "lihat-user.h"
#include "cari-user.h"
#include "lihat-antrian.h"
#include "tambah-dokter.h"
#include "diagnosis.h"
#include "ngobatin.h"
#include "pulang.h"
#include "daftar-checkup.h"
#include "antrian-saya.h"
#include "minum-obat.h"
#include "penawar.h"
#include "exit.h"
#include "user.h"
#include "ruangan.h"
#include "obat.h"
#include "antrian.h"
#include "utils.h"
#include "penyakit.h"

#define MAX_OPSI 50
#define MAX_DOKTER 10

void lanjutkanProgram(char *opsi) {
    printf("Apakah anda ingin melanjutkan program? jika iya ketik opsi lain selain 'EXIT': ");
    scanf("%s", opsi);
}

int main(int argc, char *argv[]) {
    Session session;
    bool run = true;
    char opsi[MAX_OPSI];
    UserSet userSet;
    userSet.count = 0;
    RuanganList ruanganList;
    DokterQueueMap dokterMap[MAX_DOKTER];
    int jumlahDokter = 0;

    if (argc < 2) {
        printf("Penggunaan: ./nama_program <jumlah_ruangan>\n");
        return 1;
    }

    int jumlahRuanganDariArgumen = atoi(argv[1]);
    if (jumlahRuanganDariArgumen <= 0 || jumlahRuanganDariArgumen > MAKS_RUANGAN) {
        printf("Jumlah ruangan tidak valid (harus antara 1 dan %d).\n", MAKS_RUANGAN);
        return 1;
    }
    
    ruanganList.jumlahRuangan = jumlahRuanganDariArgumen;
    for (int i = 0; i < ruanganList.jumlahRuangan; i++) {
        ruanganList.data[i].id = i + 1;
    }
    for (int i = 0; i < ruanganList.jumlahRuangan; i++) {
        strcpy(ruanganList.data[i].dokter, "");
        ruanganList.data[i].jumlahPasienDalamRuangan = 0;
    }

    registerUser(&userSet, 88, "zeru", "pass77", "Manager", "-");
    registerUser(&userSet, 10, "neronimo", "pass1010", "Dokter", "-");
    registerUser(&userSet, 11, "ciciko", "pass1111", "Dokter", "-");
    registerUser(&userSet, 12, "cacako", "pass1212", "Dokter", "-");
    registerUser(&userSet, 13, "kroket", "pass1313", "Dokter", "-");
    registerUser(&userSet, 15, "risol", "pass1515", "Dokter", "-");
    registerUser(&userSet, 1, "stewart", "pass11", "Pasien", "-");
    registerUser(&userSet, 7, "tuart", "paturrt", "Pasien", "-");
    registerUser(&userSet, 2, "gro", "pass22", "Pasien", "COVID-19");
    registerUser(&userSet, 3, "kebin", "pass33", "Pasien", "-");
    registerUser(&userSet, 6, "nikeb", "pnikeb", "Pasien", "-");
    registerUser(&userSet, 4, "pop", "pass44", "Pasien", "Diabetes Mellitus");
    registerUser(&userSet, 8, "minonette", "pass88", "Pasien", "-");
    registerUser(&userSet, 9, "tobo", "pass99", "Pasien", "-");
    registerUser(&userSet, 24, "ropik", "pass240", "Pasien", "-");
    registerUser(&userSet, 5, "opor", "oporkanajala", "Pasien", "-");
    registerUser(&userSet, 16, "tobokan", "pass1234", "Pasien", "-");
    registerUser(&userSet, 100, "pendatang", "pendatangbaru", "Pasien", "-");
    registerUser(&userSet, 20, "popokan", "passpopokan", "Pasien", "-");

    qsort(userSet.data, userSet.count, sizeof(User), compareByIDAsc);

    refreshDokterMap(dokterMap, &jumlahDokter, &userSet);

    for (int i = 0; i < jumlahDokter; i++) {
        dokterMap[i].antrian.head = 0;
        dokterMap[i].antrian.tail = 0;
    }

    char* nama_penyakit[6];
    nama_penyakit[1] = "Influenza";
    nama_penyakit[2] = "COVID-19";
    nama_penyakit[3] = "Hipertensi";
    nama_penyakit[4] = "Diabetes Mellitus";
    nama_penyakit[5] = "Anemia";

    char* nama_obat[6];
    nama_obat[1] = "Oseltamivir";
    nama_obat[2] = "Vitamin C";
    nama_obat[3] = "Remdesivir";
    nama_obat[4] = "Lisinopril";
    nama_obat[5] = "Metformin";

    // [obat_id, penyakit_id, urutan_minum]
    int data_mapping[][3] = {
        {1, 1, 1},   // Oseltamivir untuk Influenza, urutan 1
        {3, 2, 1},   // Remdesivir untuk COVID-19, urutan 1
        {2, 1, 2},   // Vitamin C untuk Influenza, urutan 2
        {4, 4, 2},   // Lisinopril untuk Diabetes Mellitus, urutan 2
        {4, 3, 1},   // Lisinopril untuk Hipertensi, urutan 1
        {5, 4, 1},   // Metformin untuk Diabetes Mellitus, urutan 1
        {2, 5, 2},   // Vitamin C untuk Anemia, urutan 2
        {3, 4, 3},   // Remdesivir untuk Diabetes Mellitus, urutan 3
        {2, 4, 4},   // Vitamin C untuk Diabetes Mellitus, urutan 4
        {3, 5, 1}    // Remdesivir untuk Anemia, urutan 1
    };
    int n_data_mapping = 10;

    PenyakitObatMap mappingObat[6];

    for (int i = 1; i <= 5; i++) {
        strcpy(mappingObat[i].penyakit, nama_penyakit[i]);
        mappingObat[i].jumlahObat = 0;
    }

    for (int i = 0; i < n_data_mapping; i++) {
        int obat_id = data_mapping[i][0];
        int penyakit_id = data_mapping[i][1];
        int urutan = data_mapping[i][2];
        strcpy(mappingObat[penyakit_id].daftarObat[urutan - 1], nama_obat[obat_id]);
        if (mappingObat[penyakit_id].jumlahObat < urutan)
        mappingObat[penyakit_id].jumlahObat = urutan;
    }

    InventoryObat inventorySet[CAPACITY] = {0};
    StackPerut perutSet[CAPACITY] = {0};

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
            S01_lihatRuangan(&ruanganList);
            lanjutkanProgram(opsi);
        } else if (strcmp(opsi, "LIHAT_USER") == 0) {
            F07_lihatUser(userSet.data, userSet.count, session);
            lanjutkanProgram(opsi);
        } else if (strcmp(opsi, "LIHAT_PASIEN") == 0) {
            F07_lihatPasien(userSet.data, userSet.count, session);
            lanjutkanProgram(opsi);
        } else if (strcmp(opsi, "LIHAT_DOKTER") == 0) {
            F07_lihatDokter(userSet.data, userSet.count, session);
            lanjutkanProgram(opsi);
        } else if (strcmp(opsi, "CARI_USER") == 0) {
            F08_cariUser(&userSet, session);
            lanjutkanProgram(opsi);
        } else if (strcmp(opsi, "CARI_PASIEN") == 0) {
            F08_cariPasien(&userSet, session);
            lanjutkanProgram(opsi);
        } else if (strcmp(opsi, "CARI_DOKTER") == 0) {
            F08_cariDokter(&userSet, session);
            lanjutkanProgram(opsi);
        } else if (strcmp(opsi, "LIHAT_ANTRIAN") == 0) {
            S02_lihatAntrian(&ruanganList, dokterMap, jumlahDokter, session);
            lanjutkanProgram(opsi);
        } else if (strcmp(opsi, "TAMBAH_DOKTER") == 0) {
            F10_tambahDokter(&userSet, session);
            refreshDokterMap(dokterMap, &jumlahDokter, &userSet);
            lanjutkanProgram(opsi);
        } else if (strcmp(opsi, "ASSIGN_DOKTER") == 0) {
            F10_assignDokter(&userSet, &ruanganList);
            lanjutkanProgram(opsi);
        } else if (strcmp(opsi, "DIAGNOSIS") == 0) {
            F11_diagnosis(session, &ruanganList, &userSet);
            lanjutkanProgram(opsi);
        } else if (strcmp(opsi, "NGOBATIN") == 0) {
            F12_ngobatin(&ruanganList, &userSet, mappingObat, JUMLAH_PENYAKIT, inventorySet, session);
            lanjutkanProgram(opsi);
        } else if (strcmp(opsi, "PULANGDOK") == 0) {
            F13_pulangDok(session, &userSet, inventorySet, perutSet, mappingObat, JUMLAH_PENYAKIT, &ruanganList, dokterMap, jumlahDokter);
            lanjutkanProgram(opsi);
        } else if (strcmp(opsi, "DAFTAR_CHECKUP") == 0) {
            F14_daftarCheckUp(&session, &userSet, dokterMap, jumlahDokter, &ruanganList);
            lanjutkanProgram(opsi);
        } else if (strcmp(opsi, "ANTRIAN") == 0) {
            F15_antrian(session, &ruanganList, dokterMap, jumlahDokter);
            lanjutkanProgram(opsi);
        } else if (strcmp(opsi, "MINUM_OBAT") == 0) {
            int id = session.currentUser.id;
            F16_minumObat(&inventorySet[id], &perutSet[id]);
            lanjutkanProgram(opsi);
        } else if (strcmp(opsi, "PENAWAR") == 0) {
            int id = session.currentUser.id;
            F17_penawar(&perutSet[id], &inventorySet[id]);
            lanjutkanProgram(opsi);
        } else if (strcmp(opsi, "EXIT") == 0) {
            F18_exitProgram(&run);
        } else {
            printf("Opsi tidak dikenali. Silakan coba lagi.\n");
            lanjutkanProgram(opsi);
        }
    }
    return 0;
}
