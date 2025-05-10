#ifndef UTILS_H
#define UTILS_H

#include "typedef.h"

// Mendaftarkan user baru ke userSet
// I.S. userSet terdefinisi, username unik
// F.S. Menambahkan user baru ke dalam userSet
void registerUser(UserSet *userSet, char *username, char *password, char *role);

// Mengecek apakah suatu username sudah digunakan
// I.S. userSet dan username terdefinisi
// F.S. Mengembalikan true jika username sudah ada, false jika belum
bool isUsernameTaken(UserSet *userSet, char *username);

#endif
