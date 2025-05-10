#ifndef UTILS_H
#define UTILS_H

#include "typedef.h"

bool isUsernameTaken(UserSet *userSet, char *username);
void registerUser(UserSet *userSet, char *username, char *password, char *role);

#endif
