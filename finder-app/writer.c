#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <syslog.h>
#include <unistd.h>

static int write_all(int fd, const char *data, size_t length)
{
    while (length > 0) {
        ssize_t written = write(fd, data, length);

        if (written < 0) {
            if (errno == EINTR) {
                continue;
            }
            return -1;
        }
        if (written == 0) {
            errno = EIO;
            return -1;
        }

        data += written;
        length -= (size_t)written;
    }

    return 0;
}

int main(int argc, char *argv[])
{
    int fd;

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <filepath> <string>\n", argv[0]);
        return EXIT_FAILURE;
    }

    openlog("writer", LOG_PID, LOG_USER);
    syslog(LOG_DEBUG, "Writing %s to %s", argv[2], argv[1]);

    fd = open(argv[1], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        syslog(LOG_ERR, "Failed to open %s: %s", argv[1], strerror(errno));
        closelog();
        return EXIT_FAILURE;
    }

    if (write_all(fd, argv[2], strlen(argv[2])) < 0) {
        int write_errno = errno;

        syslog(LOG_ERR, "Failed to write to %s: %s",
               argv[1], strerror(write_errno));
        if (close(fd) < 0) {
            syslog(LOG_ERR, "Failed to close %s: %s",
                   argv[1], strerror(errno));
        }
        closelog();
        return EXIT_FAILURE;
    }

    if (close(fd) < 0) {
        syslog(LOG_ERR, "Failed to close %s: %s", argv[1], strerror(errno));
        closelog();
        return EXIT_FAILURE;
    }

    closelog();
    return EXIT_SUCCESS;
}