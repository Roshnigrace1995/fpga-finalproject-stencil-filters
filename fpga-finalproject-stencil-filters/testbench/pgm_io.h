#pragma once
#include <cstdio>
#include <cctype>
#include <stdint.h>

inline bool skip_ws_comments(FILE* f) {
    int ch;
    do {
        ch = fgetc(f);
        if (ch == '#') {
            while (ch != '\n' && ch != EOF) ch = fgetc(f);
        }
    } while (isspace(ch));
    if (ch == EOF) return false;
    ungetc(ch, f);
    return true;
}

inline bool read_token(FILE* f, int& out) {
    if (!skip_ws_comments(f)) return false;
    int val = 0, ch = fgetc(f);
    if (!isdigit(ch)) return false;
    while (isdigit(ch)) {
        val = val * 10 + (ch - '0');
        ch = fgetc(f);
    }
    if (ch != EOF) ungetc(ch, f);
    out = val;
    return true;
}

inline bool read_pgm_u8(const char* path, uint8_t* dst, int rows, int cols) {
    FILE* f = fopen(path, "rb");
    if (!f) return false;
    int c1=fgetc(f), c2=fgetc(f);
    if (c1!='P' || c2!='5') { fclose(f); return false; }

    int w=0,h=0,maxv=0;
    if (!read_token(f,w) || !read_token(f,h) || !read_token(f,maxv)) {
        fclose(f); return false;
    }
    if (w!=cols || h!=rows || maxv>255) { fclose(f); return false; }

    fgetc(f); // single whitespace
    size_t n = fread(dst, 1, (size_t)(rows*cols), f);
    fclose(f);
    return n == (size_t)(rows*cols);
}

inline bool write_pgm_u8(const char* path, const uint8_t* src, int rows, int cols) {
    FILE* f = fopen(path, "wb");
    if (!f) return false;
    fprintf(f, "P5\n%d %d\n255\n", cols, rows);
    size_t n = fwrite(src, 1, (size_t)(rows*cols), f);
    fclose(f);
    return n == (size_t)(rows*cols);
}
