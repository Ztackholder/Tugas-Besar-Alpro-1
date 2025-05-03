#ifndef HOSPITAL_H
#define HOSPITAL_H

#include <stdbool.h>

#define MAX_USERNAME 50
#define MAX_PASSWORD 50
#define MAX_ROLE 10
#define CAPACITY 100

typedef struct {
    char username[MAX_USERNAME];
    char password[MAX_PASSWORD];
    char role[MAX_ROLE];
} User;

typedef struct {
    User data[CAPACITY];
    int count;
} UserSet;

typedef struct {
    bool isLoggedIn;
    User currentUser;
} Session;

int isUsernameTaken(UserSet *userSet, char *username);

void registerUser(UserSet *userSet, char *username, char *password, const char *role);

void F10_tambahDokter(UserSet *userSet, Session session);

#endif
