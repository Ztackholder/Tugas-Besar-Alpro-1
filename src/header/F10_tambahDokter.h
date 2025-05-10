#ifndef F10_TAMBAHDOKTER_H
#define F10_TAMBAHDOKTER_H

#include "typedef.h"

// Mendaftarkan user baru ke userSet
// I.S. userSet terdefinisi, username unik
// F.S. Menambahkan user baru ke dalam userSet
void registerUser(UserSet *userSet, char *username, char *password, char *role);

// Mengecek apakah suatu username sudah digunakan
// I.S. userSet dan username terdefinisi
// F.S. Mengembalikan true jika username sudah ada, false jika belum
bool isUsernameTaken(UserSet *userSet, char *username);

// Menambahkan dokter baru oleh Manager
// I.S. session harus login sebagai Manager, userSet terdefinisi
// F.S. Dokter baru ditambahkan ke dalam userSet jika username unik
void F10_tambahDokter(UserSet *userSet, Session session);

// Meng-assign dokter ke ruangan tertentu (jika belum memiliki ruangan)
// I.S. userSet dan ruanganList terdefinisi
// F.S. Dokter diassign ke ruangan jika belum ditempati dan belum punya ruangan
void F10_assignDokter(UserSet *userSet, RuanganList *ruanganList);

#endif