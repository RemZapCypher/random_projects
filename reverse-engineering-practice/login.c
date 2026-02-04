#include<stdlib.h>
#include<stdio.h>
#include<string.h>

const char *expected_pass = "helloworld";
int main(void){
    char *password = calloc(100,sizeof(char));

    printf("Enter password\n");
    scanf("%s", password);

    if (strcmp(password, expected_pass) == 0){
        printf("Success\n");
    }
    else{
        printf("Failure\n");
    }
}
