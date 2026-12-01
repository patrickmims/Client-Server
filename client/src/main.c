#include "header.h"

FILE *error_server()
{
    FILE *filePtr = NULL;

    if((filePtr = fopen("error_log.txt", "a")) == NULL)
        exit(EXIT_FAILURE);

    return filePtr;
}

// Client

/* [ ssize_t ] (signed-size type) Difference: negavative integers.
 * It is manly used as the return type for system calls and I/O functions that
 * either return the number of bytes processed or -1 if an error occurs 
 * (such as read(), write(), recv(), and send()).
 */
#define BUFFER_SIZE 128
#define PROTOCOL 0
#define PORT 8080
#define SV_SOCK_PATH "/tmp/us_xfr"

int main(int argc, char **argv)
{
    char buffer[BUFFER_SIZE];
    int fd;
    ssize_t data; // ssize_t, signed-size type. Difference: negavative integers.
    struct sockaddr_in6 addr;

    /* Stream Sockets (SOCK_STREAM) provide a reliable, bidirectional, byte-stream
     * communication channel.
     *
     * The socket() system call creates a new socket:
     * Returns file descriptor on success, or -1 on error.
     *
     * int socket(int domain, int type, int protocol);
     * protocol is always set to 0
     * */

    if(fd = socket(AF_INET6, SOCK_STREAM, PROTOCOL) == -1)
    {
        exit(EXIT_FAILURE);
    }

    /* memset(void *, int, size_t)
     * Fill a contiguous block of memory with a specific single-byte value.
     * */
    memset(&addr, 0, sizeof(struct sockaddr_in6));

    addr.sin6_family = AF_INET6;
    addr.sin6_port = htons(PORT);

    // strncpy(addr.sun_path, SV_SOCK_PATH, sizeof(addr.sun_path) -1);
    // strncpy(addr.s6_addr, SV_SOCK_PATH, sizeof(addr.s6_addr) -1);

    if(connect(fd, (struct sockaddr *) &addr, sizeof(struct sockaddr_in6)) == 1)
    {
        exit(EXIT_FAILURE);
    }

    while((data = read(STDIN_FILENO, buffer, BUFFER_SIZE)) > 0)
    {
        if(write(fd, buffer, data) != data)
        {
            // fatal("partial/failed write");
        }
    }

    if(data == -1)
    {
        fprintf(error_server(), "Error: Server...");
    }

    exit(EXIT_SUCCESS);
}

/*
   void *memset(size_t n; void a[n], int c, size_t n);

   memset function fills the first n bytes of the memory area pointed to by a 
   with the constant byte c.
   */
