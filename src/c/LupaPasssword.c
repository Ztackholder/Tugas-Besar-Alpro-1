#include <stdio.h>
#include <string.h>
#include "hospital.h"

void RunLengthEncode (char input[], char output[]){ //input adalah username asli dari user yang akan di-encode.
    int i = 0;
    int j = 0;
    int len = strlen(input);

    while (i<len){
        int count = 1;
        while (i + count < len && input[i]==input[i+count]){
            count ++;
        }
        if (count>1){
            if (count >= 10){
                output[j++]= (count/10) + '0';
            }
            output [j++] = (count %10) + '0';
        }
        output[j++]= input[i];
        i += count;
    }
    output[j]='\0';
}

int findUserIndex(UserSet *userSet, char username[]){
    int i;
    for (i=0; i<userSet->count; i++){
        if (strcmp(userSet->data[i].username, username)== 0){
            return i;
        }
    }
    return -1;
}

void LupaPassword(UserSet *userSet){
    char username[MAX_USERNAME];
    char kodeUnik[2*MAX_USERNAME];
    char hasilEncode[2*MAX_USERNAME];

    printf(">>> LUPA PASSWORD\n");
    printf("USername: ");
    scanf("%s", username);
    printf("Kode Unik: ");
    scanf("%s", kodeUnik);

    int idx = findUserIndex(userSet, username);
    if (idx== -1){
        printf("Username tidak terdafatar!\n");
    } else {
        RunLengthEncode(username, hasilEncode);
        if (strcmp(kodeUnik, hasilEncode)== 0){
            //salam untuk role manager
            if (strcmp(userSet->data[idx].role, "Manager")==0){
                printf("Halo Manager %s, silahkan daftarkan ulang password anda!\n", username);
            }
            //salam untuk role dokter
            else if(strcmp(userSet->data[idx].role, "Dokter")==0){
                printf("Halo Dokter %s, silahkan daftarkan ulang password anda!\n",username);
            }
            //salam untuk role pasien
            else {
                printf("Halo %s, silahkan daftarkan ulang password anda!\n",username);
            }

            //input password baru
            char newPassword[MAX_PASSWORD];
            printf("Password Baru: ");
            scanf("%s", newPassword);
            strcpy(userSet->data[idx].password, newPassword);
        } 
        else {
            printf("Kode unik salah!\n");
        }
    }
}
