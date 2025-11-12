#ifndef GAUSSIAN_FILTER_H
#define GAUSSIAN_FILTER_H

#include <ap_int.h>

#define IMG_ROWS 512
#define IMG_COLS 512
#define IMG_SIZE (IMG_ROWS * IMG_COLS)

typedef ap_uint<8>   pix_t;   // pixel [0..255]
typedef ap_uint<17>  acc_t;   // up to 65280 (255*256)

void gaussian5x5_baseline(const pix_t in_img[IMG_SIZE], pix_t out_img[IMG_SIZE]);
void gaussian5x5_pipelined(const pix_t in_img[IMG_SIZE], pix_t out_img[IMG_SIZE]);

#endif
