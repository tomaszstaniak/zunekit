/* zk_picture_core: palettes, grey ramps, colour keys and masks. */
#include "zk_picture_core.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static void clut(void)
{
    /* 3x2 pens in rows of 4 bytes; pen 3 is past a 3-colour palette. */
    const unsigned char idx[] = {0, 1, 2, 9,  2, 3, 0, 9};
    const uint32_t pal[] = {0xffffffffu, 0, 0,  0, 0x80000000u, 0,  0x12345678u, 0x9a000000u, 0xbcffffffu};
    unsigned char out[3 * 2 * 4];
    zk_picture_clut_to_argb(idx, 3, 2, 4, pal, 3, out);
    const unsigned char want[] = {255,255,0,0, 255,0,128,0, 255,0x12,0x9a,0xbc,
                                  255,0x12,0x9a,0xbc, 255,0,0,0, 255,255,0,0};
    assert(!memcmp(out, want, sizeof want));
}

static void grey(void)
{
    uint32_t pal[4 * 3];
    zk_picture_grey_rgb32(pal, 4);
    assert(pal[0] == 0 && pal[3] == 0x3f3f3f3fu && pal[6] == 0x7f7f7f7fu && pal[9] == 0xbfbfbfbfu);
    for (int i = 0; i < 4; i++) assert(pal[3 * i] == pal[3 * i + 1] && pal[3 * i] == pal[3 * i + 2]);
    uint32_t one[3];
    zk_picture_grey_rgb32(one, 1);
    assert(one[0] == 0);
}

static void key_and_mask(void)
{
    unsigned char p[] = {255,1,2,3, 255,1,2,4, 128,1,2,3, 255,9,9,9};
    assert(zk_picture_key(p, 4, 0x010203) == 2);
    assert(p[0] == 0 && p[4] == 255 && p[8] == 0 && p[12] == 255);
    assert(zk_picture_has_alpha(p, 4));
    unsigned char q[9 * 2 * 4];
    memset(q, 255, sizeof q);
    assert(!zk_picture_has_alpha(q, 18));
    /* row 0: bits 1010 1010 1 ; row 1: all set */
    const unsigned char plane[] = {0xaa, 0x80, 0, 0,  0xff, 0xff, 0, 0};
    zk_picture_mask(q, 9, 2, plane, 4);
    for (int x = 0; x < 9; x++) assert(q[4 * x] == ((x & 1) ? 0 : 255));
    for (int x = 0; x < 9; x++) assert(q[4 * (9 + x)] == 255);
}

static void image_planes(void)
{
    /* 18x2, depth 3: plane 0 and plane 2 picked, plane 1 from planeonoff. */
    const uint16_t data[] = {
        0x8000, 0x4000,  0xffff, 0x0000,     /* plane 0: rows 0, 1 (2 words each) */
        0x0001, 0x8000,  0x0000, 0xc000 };   /* plane 2 */
    unsigned char pens[18 * 2];
    zk_picture_image_pens(data, 18, 2, 3, 0x5, 0x2, pens);
    assert(pens[0] == 3);            /* plane 0 bit, plane 1 on          */
    assert(pens[1] == 2);
    assert(pens[15] == 6);           /* plane 2 bit 0 of word 0          */
    assert(pens[16] == 6 && pens[17] == 3);   /* word 1: plane 2 0x8000; plane 0 0x4000 */
    for (int x = 0; x < 16; x++) assert(pens[18 + x] == 3);
    assert(pens[18 + 16] == 6 && pens[18 + 17] == 6);
    zk_picture_image_pens(data, 18, 2, 2, 0, 0x3, pens);   /* nothing picked: all 3 */
    for (int i = 0; i < 36; i++) assert(pens[i] == 3);
}

int main(void)
{
    clut();
    grey();
    key_and_mask();
    image_planes();
    puts("PASS zk_picture core: palettes, grey ramp, colour key, mask plane, image planes");
    return 0;
}
