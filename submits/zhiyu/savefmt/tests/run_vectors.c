#define _CRT_SECURE_NO_WARNINGS

#ifdef _WIN32
#define strtok_r strtok_s
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "svf.h"

static int parse_line(char *line, uint8_t *buf, size_t *len, int *expected)
{
    *len = 0;
    *expected = -1;

    char *hash = strchr(line, '#');
    if (hash) *hash = '\0';

    while (*line == ' ' || *line == '\t') line++;
    if (*line == '\0' || *line == '\n' || *line == '\r') return 0;

    char *tokens[2048];
    int n = 0;
    char *save = NULL;
    char *tok = strtok_r(line, " \t\r\n", &save);
    while (tok && n < 2048) {
        tokens[n++] = tok;
        tok = strtok_r(NULL, " \t\r\n", &save);
    }
    if (n < 2) return -1;

    char *end;
    long ec = strtol(tokens[n - 1], &end, 10);
    if (*end != '\0') return -1;
    *expected = (int)ec;
    n--;

    for (int i = 0; i < n; i++) {
        long v = strtol(tokens[i], &end, 16);
        if (*end != '\0' || v < 0 || v > 255) return -1;
        if (*len >= 1024) return -1; 
        buf[(*len)++] = (uint8_t)v;
    }
    return 1;
}

int main(int argc, char **argv)
{
    if (argc < 2) {
        fprintf(stderr, "用法: %s <vectors.txt>\n", argv[0]);
        return 2;
    }
    FILE *f = fopen(argv[1], "r");
    if (!f) { perror("打不开文件"); return 2; }

    char line[4096];
    int line_no = 0, total = 0, passed = 0, failed = 0;

    while (fgets(line, sizeof line, f)) {
        line_no++;
        uint8_t buf[1024];
        size_t len = 0;
        int expected = -1;
        
        int pr = parse_line(line, buf, &len, &expected);
        if (pr == 0) continue; 
        if (pr < 0) {
            fprintf(stderr, "第 %d 行格式错误\n", line_no);
            failed++;
            continue;
        }

        total++;
        char *name = NULL;
        size_t name_len = 0;

        int rc = svf_decode(buf, len, &name, &name_len);

        if (rc == expected) {
            if (rc == SVF_OK) {
                printf("ok   line %d: %d  (%zu bytes in)  name_hex=", line_no, rc, len);
                for (size_t i = 0; i < name_len; i++) {
                    printf("%02X", (unsigned char)name[i]);
                }
                printf("\n");
                free(name); 
            } 
            else {
                printf("ok   line %d: %d  (%zu bytes in)\n", line_no, rc, len);
            }
            passed++; 
        } 
        else {
            printf("FAIL line %d: got %d, want %d  (%zu bytes in)\n",
                   line_no, rc, expected, len);
            failed++;
        }
    }

    printf("\n%d/%d vectors passed\n", passed, total);
    fclose(f);
    if (total == 0) return 1;
    return (failed == 0 && passed == total) ? 0 : 1;
}