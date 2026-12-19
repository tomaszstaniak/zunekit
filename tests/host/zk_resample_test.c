/* zk_resample: scaling keeps light, alpha and edges. */
#include "zk_resample.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void reduction_keeps_energy(void)
{
    /* Nearest-neighbour loses alternating detail entirely. A symmetric 2x2
     * checker integrates to 50% linear light, or approximately 188 sRGB. */
    const unsigned char source[] = {255,0,0,0, 255,255,255,255,
                                    255,255,255,255, 255,0,0,0};
    unsigned char *out = NULL;
    assert(zk_resample_argb(source,2,2,1,1,&out));
    assert(out[0]==255 && out[1]>=187 && out[1]<=189);
    assert(out[1]==out[2] && out[2]==out[3]);
    free(out);
}
static void invisible_colour_does_not_bleed(void)
{
    const unsigned char source[] = {255,255,0,0, 0,0,0,255};
    unsigned char *out = NULL;
    assert(zk_resample_argb(source,2,1,1,1,&out));
    assert(out[0]>=127 && out[0]<=128);
    assert(out[1]==255 && out[2]==0 && out[3]==0);
    free(out);
}
static void alpha_overshoot_preserves_colour(void)
{
    unsigned char source[12*4], *out=NULL;
    for(int i=0;i<12;i++){
        source[4*i]=i<6?255:0;
        source[4*i+1]=source[4*i+2]=source[4*i+3]=128;
    }
    assert(zk_resample_argb(source,12,1,5,1,&out));
    for(int i=0;i<5;i++)if(out[4*i])
        for(int c=1;c<4;c++)assert(abs((int)out[4*i+c]-128)<=1);
    free(out);
}
static void identity_preserves_bytes(void)
{
    const unsigned char source[] = {0,45,67,89, 130,12,34,56, 255,255,240,3};
    unsigned char *out = NULL;
    assert(zk_resample_argb(source,3,1,3,1,&out));
    assert(out!=source && !memcmp(source,out,sizeof source));
    free(out);
}
static void constant_survives_edges_and_scaling(void)
{
    unsigned char source[7*3*4], saved[sizeof source];
    for(size_t i=0;i<sizeof source;i+=4){source[i]=143;source[i+1]=64;source[i+2]=151;source[i+3]=239;}
    memcpy(saved,source,sizeof source);
    const int sizes[][2]={{1,1},{4,2},{13,8},{512,1},{1,512}};
    for(size_t j=0;j<sizeof sizes/sizeof sizes[0];j++){
        unsigned char *out=NULL;
        assert(zk_resample_argb(source,7,3,sizes[j][0],sizes[j][1],&out));
        for(int i=0;i<sizes[j][0]*sizes[j][1];i++)
            for(int c=0;c<4;c++)assert(abs((int)out[4*i+c]-source[c])<=1);
        free(out);
    }
    assert(!memcmp(source,saved,sizeof source));
}
static void alpha_zero_is_clean_and_bounds_are_checked(void)
{
    unsigned char source[]={0,255,255,255, 0,255,0,255};
    unsigned char *out=NULL;
    assert(zk_resample_argb(source,2,1,3,2,&out));
    for(int i=0;i<3*2*4;i++)assert(out[i]==0);
    free(out);
    out=source;assert(!zk_resample_argb(source,0,1,1,1,&out) && !out);
    out=source;assert(!zk_resample_argb(source,1025,1,1,1,&out) && !out);
    out=source;assert(!zk_resample_argb(source,1,1,513,1,&out) && !out);
    out=source;assert(!zk_resample_argb(NULL,1,1,1,1,&out) && !out);
    assert(!zk_resample_argb(source,1,1,1,1,NULL));
}
/* zk_resample_argb_rect */
static void fill(unsigned char *p, long n, unsigned a, unsigned r, unsigned g, unsigned b)
{
    for(long i=0;i<n;i++){p[4*i]=(unsigned char)a;p[4*i+1]=(unsigned char)r;p[4*i+2]=(unsigned char)g;p[4*i+3]=(unsigned char)b;}
}
/* Four quarters: red, green / blue, white, of a w x h picture. */
static unsigned char *quarters(long w,long h)
{
    unsigned char *p=malloc((size_t)w*h*4);
    for(long y=0;y<h;y++)for(long x=0;x<w;x++){
        static const unsigned char c[4][3]={{255,0,0},{0,255,0},{0,0,255},{255,255,255}};
        int q=(x>=w/2)+2*(y>=h/2);
        unsigned char *o=p+4*(y*w+x);
        o[0]=255;o[1]=c[q][0];o[2]=c[q][1];o[3]=c[q][2];
    }
    return p;
}
static int near(const unsigned char *o,unsigned a,unsigned r,unsigned g,unsigned b,int tol)
{
    return abs((int)o[0]-(int)a)<=tol && abs((int)o[1]-(int)r)<=tol && abs((int)o[2]-(int)g)<=tol && abs((int)o[3]-(int)b)<=tol;
}
static void rect_identity_both_filters(void)
{
    unsigned char *src=quarters(10,6),out[10*6*4];
    for(int f=0;f<2;f++){
        memset(out,7,sizeof out);
        assert(zk_resample_argb_rect(src,10,6,40,0,0,10,6,out,10,6,f));
        assert(!memcmp(src,out,sizeof out));
    }
    free(src);
}
static void rect_quarters_survive_any_size(void)
{
    unsigned char *src=quarters(100,50);
    const long sizes[][2]={{1,1},{2,2},{7,3},{50,25},{100,50},{333,77},{20,200},{1000,500}};
    for(size_t j=0;j<sizeof sizes/sizeof sizes[0];j++)for(int f=0;f<2;f++){
        long w=sizes[j][0],h=sizes[j][1];
        unsigned char *out=malloc((size_t)w*h*4);
        assert(zk_resample_argb_rect(src,100,50,400,0,0,100,50,out,w,h,f));
        if(w>=4&&h>=4){
            assert(near(out+4*((h/4)*w+w/4),255,255,0,0,0));
            assert(near(out+4*((h/4)*w+3*w/4),255,0,255,0,0));
            assert(near(out+4*((3*h/4)*w+w/4),255,0,0,255,0));
            assert(near(out+4*((3*h/4)*w+3*w/4),255,255,255,255,0));
        }
        for(long i=0;i<w*h;i++)assert(out[4*i]==255);
        free(out);
    }
    free(src);
}
static void rect_part_and_modulo(void)
{
    /* A 6x4 picture in rows of 32 bytes; the part 3,2 2x2 is green. */
    unsigned char src[4*32],out[5*5*4];
    memset(src,0,sizeof src);
    for(int y=0;y<4;y++)fill(src+y*32,6,255,9,9,9);
    for(int y=2;y<4;y++)fill(src+y*32+3*4,2,255,0,200,0);
    for(int f=0;f<2;f++){
        assert(zk_resample_argb_rect(src,6,4,32,3,2,2,2,out,5,5,f));
        for(int i=0;i<25;i++)assert(near(out+4*i,255,0,200,0,0));
    }
}
static void rect_box_average_and_alpha(void)
{
    /* Shrinking a 2x1 black/white pair to one pixel averages; a fully
     * transparent neighbour does not darken the colour. */
    unsigned char bw[]={255,0,0,0, 255,255,255,255},one[4];
    assert(zk_resample_argb_rect(bw,2,1,8,0,0,2,1,one,1,1,ZK_RESAMPLE_SMOOTH));
    assert(near(one,255,128,128,128,1));
    unsigned char half[]={255,200,100,50, 0,0,0,0};
    assert(zk_resample_argb_rect(half,2,1,8,0,0,2,1,one,1,1,ZK_RESAMPLE_SMOOTH));
    assert(near(one,128,200,100,50,1));
    unsigned char clear[]={0,10,20,30, 0,40,50,60};
    assert(zk_resample_argb_rect(clear,2,1,8,0,0,2,1,one,1,1,ZK_RESAMPLE_SMOOTH));
    assert(one[0]==0&&one[1]==0&&one[2]==0&&one[3]==0);
    /* Growing linearly keeps the ends and stays between them. */
    unsigned char grow[8*4];
    assert(zk_resample_argb_rect(bw,2,1,8,0,0,2,1,grow,8,1,ZK_RESAMPLE_SMOOTH));
    assert(near(grow,255,0,0,0,0)&&near(grow+28,255,255,255,255,0));
    for(int i=1;i<8;i++)assert(grow[4*i+1]>=grow[4*i-3]);
}
static void rect_bounds(void)
{
    unsigned char src[4*4],out[4*4];
    memset(src,255,sizeof src);
    assert(!zk_resample_argb_rect(NULL,2,2,8,0,0,2,2,out,2,2,0));
    assert(!zk_resample_argb_rect(src,2,2,8,0,0,2,2,NULL,2,2,0));
    assert(!zk_resample_argb_rect(src,2,2,4,0,0,2,2,out,2,2,0));     /* modulo too small */
    assert(!zk_resample_argb_rect(src,2,2,8,1,0,2,2,out,2,2,0));     /* part outside */
    assert(!zk_resample_argb_rect(src,2,2,8,0,0,0,2,out,2,2,0));
    assert(!zk_resample_argb_rect(src,2,2,8,0,0,2,2,out,0,2,0));
    assert(!zk_resample_argb_rect(src,2,2,8,0,0,2,2,out,32768,1,0));
    assert(!zk_resample_argb_rect(src,2,2,8,0,0,2,2,out,2,2,2));     /* unknown filter */
}
int main(void)
{
    reduction_keeps_energy();
    invisible_colour_does_not_bleed();
    alpha_overshoot_preserves_colour();
    identity_preserves_bytes();
    constant_survives_edges_and_scaling();
    alpha_zero_is_clean_and_bounds_are_checked();
    rect_identity_both_filters();
    rect_quarters_survive_any_size();
    rect_part_and_modulo();
    rect_box_average_and_alpha();
    rect_bounds();
    puts("PASS resampling: reduction energy, alpha edges, identity, bounds and source ownership; rectangles at any size, parts, box average, linear growth");
    return 0;
}
