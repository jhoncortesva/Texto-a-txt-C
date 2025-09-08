#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

#define FILENAME "output.txt"
#define BUFSIZE 1024

int main() {
    char buffer[BUFSIZE];
    ssize_t bytes_written, bytes_read;
    int fd;

    // Write to file
    printf("Enter text to save to '%s' (end with a single line containing only 'END'):\n", FILENAME);
    buffer[0] = '\0';
    char line[BUFSIZE];
    while (1) {
        if (!fgets(line, sizeof(line), stdin)) break;
        if (strcmp(line, "END\n") == 0) break;
        strncat(buffer, line, BUFSIZE - strlen(buffer) - 1);
    }

    fd = open(FILENAME, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        perror("open for write");
        return 1;
    }
    bytes_written = write(fd, buffer, strlen(buffer));
    if (bytes_written < 0) {
        perror("write");
        close(fd);
        return 1;
    }
    close(fd);

    // Read from file
    fd = open(FILENAME, O_RDONLY);
    if (fd < 0) {
        perror("open for read");
        return 1;
    }
    printf("\nContents of '%s':\n", FILENAME);
    while ((bytes_read = read(fd, buffer, BUFSIZE-1)) > 0) {
        buffer[bytes_read] = '\0';
        printf("%s", buffer);
    }
    if (bytes_read < 0) {
        perror("read");
    }
    close(fd);

    return 0;
}