#include "utils.h"

bool isUsernameTaken(UserSet *userSet, char *username) {
    for (int i = 0; i < userSet->count; i++) {
        if (strcmp(userSet->data[i].username, username) == 0) {
            return true;
        }
    }
    return false;
}

void registerUser(UserSet *userSet, char *username, char *password, char *role) {
    strcpy(userSet->data[userSet->count].username, username);
    strcpy(userSet->data[userSet->count].password, password);
    strcpy(userSet->data[userSet->count].role, role);
    userSet->count++;
}
