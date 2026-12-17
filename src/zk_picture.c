/* SPDX-License-Identifier: MIT */
/* zk_picture: see zk_picture.h. */
#include <exec/memory.h>
#include <datatypes/datatypes.h>
#include <datatypes/datatypesclass.h>
#include <datatypes/pictureclass.h>
#include <intuition/gadgetclass.h>
#include <proto/exec.h>
#include <proto/intuition.h>
#include <clib/alib_protos.h>
/* The library base is this file's own, also when the program has one. */
#define __NOLIBBASE__
static struct Library *zk_dt_base;
#define DataTypesBase zk_dt_base
#include <proto/datatypes.h>
#include "zk_picture.h"

UBYTE *zk_picture_load(const char *file, LONG *w, LONG *h)
{
    struct BitMapHeader *bmh = NULL;
    UBYTE *px = NULL;
    Object *o;

    *w = *h = 0;
    if (!(zk_dt_base = OpenLibrary((CONST_STRPTR)"datatypes.library", 39)))
        return NULL;
    o = NewDTObject((APTR)file, DTA_GroupID, GID_PICTURE, PDTA_DestMode, PMODE_V43, PDTA_Remap, FALSE,
                    TAG_DONE);
    if (o) {
        GetDTAttrs(o, PDTA_BitMapHeader, (IPTR)&bmh, TAG_DONE);
        if (bmh && bmh->bmh_Width > 0 && bmh->bmh_Height > 0) {
            size_t n = (size_t)bmh->bmh_Width * bmh->bmh_Height, i;

            px = AllocVec(n * 4, MEMF_CLEAR);
            if (px) {
                struct pdtBlitPixelArray m;

                DoMethod(o, DTM_PROCLAYOUT, (IPTR)NULL, 1);
                m.MethodID = PDTM_READPIXELARRAY;
                m.pbpa_PixelData = px;
                m.pbpa_PixelFormat = PBPAFMT_ARGB;
                m.pbpa_PixelArrayMod = bmh->bmh_Width * 4;
                m.pbpa_Left = m.pbpa_Top = 0;
                m.pbpa_Width = bmh->bmh_Width;
                m.pbpa_Height = bmh->bmh_Height;
                if (DoMethodA(o, (Msg)&m)) {
                    *w = bmh->bmh_Width;
                    *h = bmh->bmh_Height;
                    if (bmh->bmh_Masking != mskHasAlpha)
                        for (i = 0; i < n; i++)
                            px[i * 4] = 255;
                } else {
                    FreeVec(px);
                    px = NULL;
                }
            }
        }
        DisposeDTObject(o);
    }
    CloseLibrary(zk_dt_base);
    zk_dt_base = NULL;
    return px;
}
