/* filewalk.c -- a worked POSIX file I/O example for CS376.
 *
 * Reads one text file, prints each non-empty line numbered, counts the
 * records and the longest line, and writes those two numbers to a second
 * file. It uses only open(2), fstat(2), read(2), write(2) and close(2).
 */
#define _POSIX_C_SOURCE 200809L

#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "usage: %s INPUT OUTPUT\n", argv[0]);
        return 2;
    }

    int in = open(argv[1], O_RDONLY);
    if (in < 0) {
        perror("open input");
        return 1;
    }

    struct stat st;
    if (fstat(in, &st) < 0) {
        perror("fstat");
        close(in);
        return 1;
    }

    char *buf = malloc((size_t)st.st_size + 1);
    if (buf == NULL) {
        perror("malloc");
        close(in);
        return 1;
    }

    /* Read until we have the whole file. A read can return fewer bytes
     * than asked for, so keep track of how many we already hold. */
    size_t got = 0;
    while (got < (size_t)st.st_size) {
        ssize_t n = read(in, buf + got, (size_t)st.st_size - got);
        if (n < 0) {
            if (errno == EINTR) {
                continue;
            }
            perror("read");
            free(buf);
            close(in);
            return 1;
        }
        if (n == 0) {
            break;
        }
        got += (size_t)n;
    }
    buf[got] = '\0';
    close(in);

    /* Walk the buffer once: print every non-empty line, count records,
     * and remember the longest line. */
    size_t records = 0, longest = 0, len = 0;
    for (size_t i = 0; i <= got; i++) {
        if (i == got || buf[i] == '\n') {
            if (len > 0) {
                printf("%3zu | %.*s\n", ++records, (int)len, buf + i - len);
                if (len > longest) {
                    longest = len;
                }
            }
            len = 0;
        } else {
            len++;
        }
    }
    printf("records: %zu, longest line: %zu characters\n", records, longest);

    /* Write the report with open/write/close. O_TRUNC starts from an
     * empty file, and 0644 is the mode used when the file is created. */
    int out = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (out < 0) {
        perror("open output");
        free(buf);
        return 1;
    }
    char report[128];
    int m = snprintf(report, sizeof report, "records=%zu\nlongest=%zu\n", records, longest);
    if (write(out, report, (size_t)m) != m) {
        perror("write");
        close(out);
        free(buf);
        return 1;
    }
    if (close(out) < 0) {
        perror("close output");
        free(buf);
        return 1;
    }

    free(buf);
    return 0;
}
