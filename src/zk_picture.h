/* SPDX-License-Identifier: MIT */
/* zk_picture: reads a picture file of any format the system's datatypes
 * know into memory, as zk_imageview wants it. */
#ifndef ZK_PICTURE_H
#define ZK_PICTURE_H

#include <exec/types.h>

/* The picture as w x h pixels of four bytes A, R, G, B (RECTFMT_ARGB), or
 * NULL when the file is missing, is no picture or there is no memory. A
 * picture without an alpha channel is opaque. Give it back with FreeVec().
 * Opens datatypes.library for the call. */
UBYTE *zk_picture_load(const char *file, LONG *w, LONG *h);

#endif
