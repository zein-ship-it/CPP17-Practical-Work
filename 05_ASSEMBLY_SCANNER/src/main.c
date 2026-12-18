#include <stdio.h>
#include <stdint.h>
#include <sys/stat.h>

extern long find_sig(const uint8_t *, long, const uint8_t *, long);
extern long scan_file(const char *, const uint8_t *, long);
extern long scan_dir(const char *, const uint8_t *, long);

static const uint8_t SIGNATURE[] = {
    0xCA, 0xFE, 0xBA, 0xBE, 0x00, 0x01
};

void report_result(const char *path, long result)
{
    if (result >= 0)
        printf("[DETECTED] %s (offset 0x%lx)\n", path, result);
    else if (result == -1)
        printf("[clean]    %s\n", path);
    else
        printf("[error]    %s\n", path);
}

int main(int argc, char **argv)
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file|directory>\n", argv[0]);
        return 1;
    }

    struct stat st;
    if (stat(argv[1], &st) != 0) {
        perror("stat");
        return 1;
    }

    long siglen = sizeof(SIGNATURE);

    if (S_ISDIR(st.st_mode)) {
        long count = scan_dir(argv[1], SIGNATURE, siglen);
        if (count < 0) {
            fprintf(stderr, "Cannot scan directory\n");
            return 1;
        }
        printf("Infected files: %ld\n", count);
    } else {
        report_result(argv[1], scan_file(argv[1], SIGNATURE, siglen));
    }

    return 0;
}
