/* uses gri0.c from cairims to repupose grid code trndot.c ibut to do to do a simple grid */
#include <cairo/cairo.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define CW 800 // canvas width
#define CH 600 // canvas height
#define TMAR 80 // top maring ... usually this will be biggest
#define BMAR 40
#define LMAR 40
#define RMAR 40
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
pos_t *rsv2lo2(float *v, float hbarsz, float dwh, pos_t cnt, pos_t dtl)
{
    int i, j;

    int totpoints = (1+HBARNUMS)*5;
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

int main (int argc, char *argv[])
{
    int i, j;

    // Canvas rectangle
    cairo_surface_t *surface = cairo_image_surface_create (CAIRO_FORMAT_ARGB32, CW, CH);
    cairo_t *cr = cairo_create (surface);
    cairo_rectangle (cr, 0, 0, CW, CH);
    cairo_set_source_rgba (cr, 0, 0, 0, 0.95); /*  final number is alpha, 1.0 is opaque */
    cairo_fill (cr);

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

    // pos_t *lb = rsv2lo(v, HBARNUMS, VBARNUMS, dh, dwh, cnt);
    pos_t *lb = rsv2lo2(v, hbarsz, dwh, cnt, dtl);

    for(i=0;i<HBARNUMS+1;++i) {
        for(j=0;j<5;++j) 
            printf("(%2.2f,%2.2f) ", lb[i*5+j].x, lb[i*5+j].y);
        printf("\n"); 
    }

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

     free(lb);
     // 
     /* Write output and clean up */
     cairo_surface_write_to_png (surface, "m2.png");
     cairo_destroy (cr);
     cairo_surface_destroy (surface);

     return 0;
}
