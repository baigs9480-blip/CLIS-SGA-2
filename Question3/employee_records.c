#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <errno.h>

typedef struct {
    int id;
    char name[32];
    float salary;
} Employee;

static int write_full(int fd, const void *buffer, size_t size) {
    const char *data = buffer;
    size_t written_total = 0;

    while (written_total < size) {
        ssize_t written = write(fd, data + written_total, size - written_total);
        if (written < 0) {
            if (errno == EINTR) {
                continue;
            }
            return -1;
        }
        written_total += (size_t)written;
    }
    return 0;
}

static int read_full(int fd, void *buffer, size_t size) {
    char *data = buffer;
    size_t read_total = 0;

    while (read_total < size) {
        ssize_t bytes_read = read(fd, data + read_total, size - read_total);
        if (bytes_read < 0) {
            if (errno == EINTR) {
                continue;
            }
            return -1;
        }
        if (bytes_read == 0) {
            return -1;
        }
        read_total += (size_t)bytes_read;
    }
    return 0;
}

int main(void) {
    Employee employees[3] = {
        {101, "Aarav", 35000.0f},
        {102, "Meera", 42000.0f},
        {103, "Kabir", 39000.0f}
    };

    int fd = open("employees.dat", O_CREAT | O_TRUNC | O_RDWR, 0644);
    if (fd < 0) {
        perror("open failed");
        return 1;
    }

    printf("Created employees.dat using open().\n");

    for (int i = 0; i < 3; i++) {
        if (write_full(fd, &employees[i], sizeof(Employee)) < 0) {
            perror("write failed");
            close(fd);
            return 1;
        }
    }
    printf("Wrote 3 employee records using write().\n");

    Employee updated = {102, "Meera", 47000.0f};
    int update_record_number = 2;
    off_t update_position = (off_t)(update_record_number - 1) * sizeof(Employee);

    if (lseek(fd, update_position, SEEK_SET) == (off_t)-1) {
        perror("lseek failed");
        close(fd);
        return 1;
    }

    if (write_full(fd, &updated, sizeof(Employee)) < 0) {
        perror("update write failed");
        close(fd);
        return 1;
    }
    printf("Updated employee 102 without rewriting the complete file.\n");

    int required_record = 3;
    Employee retrieved;
    off_t read_position = (off_t)(required_record - 1) * sizeof(Employee);

    if (lseek(fd, read_position, SEEK_SET) == (off_t)-1) {
        perror("lseek failed");
        close(fd);
        return 1;
    }

    if (read_full(fd, &retrieved, sizeof(Employee)) < 0) {
        perror("read failed");
        close(fd);
        return 1;
    }

    printf("Retrieved record 3: ID=%d, Name=%s, Salary=%.2f\n",
           retrieved.id, retrieved.name, retrieved.salary);

    if (close(fd) < 0) {
        perror("close failed");
        return 1;
    }

    printf("Closed the file using close().\n");
    return 0;
}
