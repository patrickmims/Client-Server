#include "header.h"

// Client
int main(int argc, char **argv)
{
    char buf[BUF_SIZE];
    int fd;
    ssize_t numRead;
    struct sockaddr_un addr;

    if(fd = socket(AF_UNIX, SOCK_STREAM, 0))
        exit(EXIT_FAILURE);

    // Construct server address and make the connection 
    memset(&addr, 0, sizeof(struct sockaddr_un));
    addr.sun_family = AF_UNIX;

    return 0;
}

/*
void *memset(size_t n; void a[n], int c, size_t n);

memset function fills the first n bytes of the memory area pointed to by a 
with the constant byte c.
*/
