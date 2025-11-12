#ifndef BILATERAL_FILTER_PIPE_H
#define BILATERAL_FILTER_PIPE_H

#include <ap_int.h>
#include "bilateral_filter_base.h"  // reuses IMG_ROWS/IMG_COLS/pix_t

// Top (pipelined)
void bilateral_pipelined(const pix_t in[IMG_SIZE], pix_t out[IMG_SIZE],
                         float sigma_r = 20.0f);

#endif
