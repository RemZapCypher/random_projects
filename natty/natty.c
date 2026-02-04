#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <pty.h>
#include <sys/select.h>
#include <unistd.h>
#include <stdbool.h>

static int32_t masterfd; // masterfiledescriptor

//size_t is variable size, variable
size_t readfrompty(void){
   static char buf[SHRT_MAX];
   static uint32_t buflen = 0; 

   int32_t nbytes = read(masterfd, buf + buflen, sizeof(buf) - buflen);
   buflen += nbytes
}

int main(void)
{
    if(forkpty(&masterfd, NULL,NULL, NULL) == 0) // == 0 no error
    {
        execlp("/usr/bin/bash", "bash", NULL);
        perror("execlp"); // throw error
        exit(1);
    }

    bool running = true;

    fd_set fdset;
    while(running)
    {
        FD_ZERO(&fdset); // zero out FD 
        FD_SET(masterfd, &fdset); // set of multiple FD: FD_SET

        select(masterfd+1, &fdset, NULL, NULL, NULL);

        if(FD_ISSET(masterfd, &fdset)) {
            // readfrompty();
        }

    }



    printf("Hello world\n");
    return EXIT_SUCCESS;
}
