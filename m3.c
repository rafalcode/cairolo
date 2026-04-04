#include <cairo/cairo.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define CW 320 // canvas width
#define CH 240 // canvas height
#define TMAR 20 // top maring ... usually this will be biggest
#define BMAR 10
#define LMAR 10
#define RMAR 10
#define ITM 6 // top maring ... usually this will be biggest
#define IBM 6
#define ILM 8
#define IRM 8

#define HBARNUMS 4
// #define VBARNUMS 5 // well 5 is hard coded. A central line and two columns either side.

typedef struct /* pos_t */
{
    float x, y;
} pos_t;

// pos_t *rsv2lo(float *v, int HBARNUMS, int VBARNUMS, float dh, float dwh, pos_t cnt)
typedef struct /* afma_t */
{
    float xx, xy;
    float yx, yy;
    float x0, y0;
} afma_t;

pos_t *afapply(const afma_t *m, const pos_t *p, const int sz)
{
    int i;
    pos_t *newp=malloc(sz*sizeof(pos_t));

    for(i=0;i<sz;++i) {
        newp[i].x = m->xx*p[i].x + m->xy*p[i].y + m->x0;
        newp[i].y = m->yx*p[i].x + m->yy*p[i].y + m->y0;
    }
    return newp;
}

pos_t *rsv2lo2(float *v, float hbarsz, float dwh, pos_t cnt, pos_t dtl, int totpoints)
{
    int i, j;

    pos_t *lb=calloc(totpoints, sizeof(pos_t)); /* ori: origin, lb, last bar, */

    for(i=2;i>0;--i) {
        lb[2-i].x = cnt.x-v[i]*dwh; 
    }
    for(i=0;i<3;++i) {
        lb[i+2].x = cnt.x+v[i]*dwh; 
    }

    // now the rest of the x's will repeat the same sequence
    for(i=1;i<HBARNUMS+1;++i)
        for(j=0;j<5;++j) 
            lb[i*5+j].x = lb[(i-1)*5+j].x;

    for(i=0;i<HBARNUMS+1;++i)
        for(j=0;j<5;++j) 
            lb[i*5+j].y = dtl.y + i*hbarsz;

    return lb;
}

void drawset(cairo_t *cr, pos_t *lb)
{
    int i, j;
    // dot placements
    cairo_set_source_rgba(cr, 0.65, 0.8, 0.45, 0.6);
    for(i=0;i<HBARNUMS+1;i++){
        for(j=0;j<5;j++){
            if(j==2)
                continue; // don't draw the middle point.
            cairo_arc(cr, lb[i*5+j].x, lb[i*5+j].y, 2, 0, 2 * M_PI);
            cairo_fill(cr);
        }
    }
    // rectangles
    cairo_set_source_rgb(cr, 0.85, 0.5, 0.65);
    float xext= lb[1].x - lb[0].x -ILM-IRM;
    float yext= lb[5].y - lb[0].y -ITM-IBM;
    for(i=0;i<HBARNUMS;i++) {
        for(j=0;j<5;j++) {
            if((j==0) | (j==3)) {
                cairo_rectangle(cr, lb[i*5+j].x+ILM, lb[i*5+j].y+ITM, xext, yext);
                cairo_fill(cr);
            }
        }
    }
}


void drawset2(cairo_t *cr, pos_t *lb)
{
    int i, j;
    // dot placements
    cairo_set_source_rgba(cr, 0.65, 0.8, 0.45, 0.6);
    for(i=0;i<HBARNUMS+1;i++){
        for(j=0;j<5;j++){
            if(j==2)
                continue; // don't draw the middle point.
            cairo_arc(cr, lb[i*5+j].x, lb[i*5+j].y, 2, 0, 2 * M_PI);
            cairo_fill(cr);
        }
    }
    // rectangles
    cairo_set_source_rgb(cr, 0.85, 0.5, 0.65);
    float xext= lb[1].x - lb[0].x -ILM-IRM;
    float yext= lb[5].y - lb[0].y -ITM-IBM;
    // RHS
    for(i=0;i<HBARNUMS;i++) {
        cairo_rectangle(cr, lb[i*5+3].x+ILM, lb[i*5+3].y+ITM, xext, yext);
        cairo_fill(cr);
    }
    // cairo_rectangle(cr, lb[2*5+0].x+ILM, lb[2*5+0].y+ITM, xext, yext);
    float midl = lb[1*5+0].y + (lb[2*5+0].y - lb[1*5+0].y)/2; // mid left
    cairo_rectangle(cr, lb[1*5+0].x+ILM, midl +ITM, xext, yext);
    cairo_fill(cr);
}

void drawset3(cairo_t *cr, pos_t *lb)
{
    int i, j;
    // dot placements
    cairo_set_source_rgba(cr, 0.65, 0.8, 0.45, 0.6);
    for(i=0;i<HBARNUMS+1;i++){
        for(j=0;j<5;j++){
            if(j==2)
                continue; // don't draw the middle point.
            cairo_arc(cr, lb[i*5+j].x, lb[i*5+j].y, 2, 0, 2 * M_PI);
            cairo_fill(cr);
        }
    }
    // rectangles
    cairo_set_source_rgb(cr, 0.85, 0.5, 0.65);
    float xext= lb[1].x - lb[0].x -ILM-IRM;
    float yext= lb[5].y - lb[0].y -ITM-IBM;
    // RHS
    for(i=0;i<HBARNUMS;i++) {
        cairo_rectangle(cr, lb[i*5+3].x, lb[i*5+3].y, xext, yext);
        cairo_fill(cr);
    }
    // cairo_rectangle(cr, lb[2*5+0].x+ILM, lb[2*5+0].y+ITM, xext, yext);
    float midl = lb[1*5+0].y + (lb[2*5+0].y - lb[1*5+0].y)/2; // mid left
    cairo_rectangle(cr, lb[1*5+0].x+ILM, midl +ITM, xext, yext);
    cairo_fill(cr);
}

int main (int argc, char *argv[])
{
    // Canvas rectangle
    cairo_surface_t *surface = cairo_image_surface_create (CAIRO_FORMAT_ARGB32, CW, 2*CH);
    cairo_t *cr = cairo_create (surface);
    cairo_rectangle (cr, 0, 0, CW, 2*CH);
    cairo_set_source_rgba (cr, 0, 0, 0, 0.95); /*  final number is alpha, 1.0 is opaque */
    cairo_fill (cr);
    int i;
    // now the drawable
    pos_t dtl;
    dtl.x=LMAR; // dtl: drawable top left
    dtl.y=TMAR;
    float dw=CW-LMAR-RMAR; // drawable width extent
    float dwh=dw/2; 
    printf("dwh %2.2f\n", dwh); 

    float dh=CH-TMAR-BMAR; // drawable height extent
    float hbarsz=dh/HBARNUMS;

    // drawable colo
    cairo_rectangle (cr, dtl.x, dtl.y, dw, dh);
    cairo_set_source_rgba (cr, .2, .2, .2, .95); /*  final number is alpha, 1.0 is opaque */
    cairo_fill (cr);

    pos_t cnt;
    cnt.x=LMAR+dwh;

    float v[3]={0, 0.333, 1};

    int totpoints = (1+HBARNUMS)*5;
    pos_t *lb = rsv2lo2(v, hbarsz, dwh, cnt, dtl, totpoints);
    drawset2(cr, lb);

    // repeat this below
    // Example: translate by (100, 50)
    afma_t m = {
        -1, 0,   // xx, xy
        0, 1,   // yx, yy
        CW, CH // x0, y0
    };
    afma_t m2 = {
        1, 0,   // xx, xy
        0, 1,   // yx, yy
        0, CH // x0, y0
    };

    // the second grey drawable:
    pos_t *ndtl0=afapply(&m2, &dtl, 1);
    pos_t ndtl=*ndtl0; // for convenience
    cairo_rectangle (cr, ndtl.x, ndtl.y, dw, dh);
        printf("%2.2f,%2.2f\n", ndtl.x, ndtl.y);
    cairo_set_source_rgba (cr, .2, .2, .2, .95); /*  final number is alpha, 1.0 is opaque */
    cairo_fill (cr);

    pos_t *nlb=afapply(&m, lb, totpoints);
    for(i=0;i<totpoints;++i) 
        printf("%2.2f,%2.2f -> %2.2f,%2.2f\n", lb[i].x, lb[i].y, nlb[i].x, nlb[i].y);
    drawset2(cr, nlb);

    free(lb);
    free(nlb);
    free(ndtl0);

    /* Write output and clean up */
    cairo_surface_write_to_png (surface, "m3.png");
    cairo_destroy (cr);
    cairo_surface_destroy (surface);

    return 0;
}
