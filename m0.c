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
#define ITM 4 // top maring ... usually this will be biggest
#define IBM 4
#define ILM 6
#define IRM 6

#define HBARNUMS 5
#define VBARNUMS 5

typedef struct /* pos_t */
{
    float x, y;
} pos_t;

// pos_t *rsv2lo(float *v, int HBARNUMS, int VBARNUMS, float dh, float dwh, pos_t cnt)
pos_t *rsv2lo2(float *v, float dh, float dwh, pos_t cnt, pos_t dtl)
{
    int i, j;

    float hbarsz=dh/HBARNUMS; // y direction.
    int totpoints = (1+HBARNUMS)*VBARNUMS;
    pos_t *lb=calloc(totpoints, sizeof(pos_t)); /* ori: origin, lb, last bar, */

    for(i=2;i>0;--i) {
        lb[2-i].x = cnt.x-v[i]*dwh; 
        printf("%2.2f ", cnt.x-v[i]*dwh); 
    }
    for(i=0;i<3;++i) {
        printf("%2.2f ", cnt.x+v[i]*dwh); 
        lb[i+2].x = cnt.x+v[i]*dwh; 
    }
    printf("\n"); 
    for(i=0;i<5;++i)
        printf("%2.2f ", lb[i].x);
    printf("\n"); 

    // now the rest of the x's will repeat the same sequence
    for(i=1;i<6;++i)
        for(j=0;j<5;++j) 
            lb[i*5+j].x = lb[(i-1)*5+j].x;

    for(i=0;i<6;++i)
        for(j=0;j<5;++j) 
            lb[i*5+j].y = dtl.y + i*hbarsz;

    return lb;
}

pos_t *rsv2lo3(float *v, float dh, float dwh, pos_t cnt, pos_t dtl)
{
    // superimposes inner dots, except in first and last.
    int i, j;

    float hbarsz=dh/HBARNUMS; // y direction.
    int totpoints = (1+HBARNUMS+HBARNUMS-1)*(VBARNUMS-1)
    pos_t *lb=calloc(totpoints, sizeof(pos_t)); /* ori: origin, lb, last bar, */

    int mod;

    // we're at the centre and move leftwards, not including the centre
    for(i=2;i>0;--i) {
        mod=(2-i)%2;
        if(mod)
            lb[2-i].x = cnt.x-v[i]*dwh - IRM; 
        else 
            lb[2-i].x = cnt.x-v[i]*dwh + ILM; 
    }
    for(i=0;i<2;++i) {
        mod=i%2;
        if(!mod)
            lb[i+1].x = cnt.x+v[i+1]*dwh +ILM; 
        else 
            lb[i+1].x = cnt.x+v[i+1]*dwh - IRM;
    }

    // now the rest of the x's will repeat the same sequence
    for(i=1;i<HBARNUMS+1+HBARNUMS-1;++i)
        for(j=0;j<4;++j) 
            lb[i*4+j].x = lb[(i-1)*4+j].x;

    int first=0;
    for(j=0;j<4;++j) {
        lb[first*4+j].y = dtl.y +ITM;
    }
    int last=HBARNUMS+1+HBARNUMS-1-1;
    for(j=0;j<5;++j) {
        if(j==2)
            continue;
        lb[last*5+j].y = dtl.y +dh -IBM;
    }

    for(i=1;i<last;++i) 
        if(i==HBARNUMS+1+HBARNUMS-1-1)
            lb[i*5+j].y = dtl.y + i*hbarsz -IBM;
        else if(i==0)
            lb[i*5+j].y = dtl.y + i*hbarsz + ITM;
        else {
            lb[i*5+j].y = dtl.y + i*hbarsz - IBM;
            lb[i*5+j].y = dtl.y + i*hbarsz + ITM;
        }
    }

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

    // drawable colo
    cairo_rectangle (cr, dtl.x, dtl.y, dw, dh);
    cairo_set_source_rgba (cr, .2, .2, .2, .95); /*  final number is alpha, 1.0 is opaque */
    cairo_fill (cr);



    pos_t cnt;
    cnt.x=LMAR+dwh;

    float v[3]={0, 0.5, 1};

    // pos_t *lb = rsv2lo(v, HBARNUMS, VBARNUMS, dh, dwh, cnt);
    pos_t *lb = rsv2lo2(v, dh, dwh, cnt, dtl);

    for(i=0;i<6;++i) {
        for(j=0;j<5;++j) 
            printf("(%2.2f,%2.2f) ", lb[i*5+j].x, lb[i*5+j].y);
        printf("\n"); 
    }

    cairo_set_source_rgba(cr, 0.65, 0.8, 0.45, 0.6);
    for(i=0;i<6;i++){
        for(j=0;j<5;j++){
            // printf("%4.4f %4.4f\n", lb[i].x, lb[i].y);
            cairo_arc(cr, lb[i*VBARNUMS+j].x, lb[i*VBARNUMS+j].y, 2, 0, 2 * M_PI);
            cairo_fill(cr);
            // if(j) {
            //     cairo_move_to(cr,lb[i*VBARNUMS+j-1].x, lb[i*VBARNUMS+j-1].y);
            //     cairo_line_to(cr,lb[i*VBARNUMS+j].x, lb[i*VBARNUMS+j].y);
            // }

            // // cairo_move_to(cr,ori.h,ori.v);
            // cairo_stroke(cr);
        }
    }
    free(lb);

    lb = rsv2lo3(v, dh, dwh, cnt, dtl);

    for(i=0;i<6;++i) {
        for(j=0;j<5;++j) 
            printf("(%2.2f,%2.2f) ", lb[i*5+j].x, lb[i*5+j].y);
        printf("\n"); 
    }

    cairo_set_source_rgba(cr, 0.35, 0.8, 0.75, 0.6);
    for(i=0;i<6;i++){
        for(j=0;j<5;j++){
            // printf("%4.4f %4.4f\n", lb[i].x, lb[i].y);
            cairo_arc(cr, lb[i*VBARNUMS+j].x, lb[i*VBARNUMS+j].y, 2, 0, 2 * M_PI);
            cairo_fill(cr);
            // if(j) {
            //     cairo_move_to(cr,lb[i*VBARNUMS+j-1].x, lb[i*VBARNUMS+j-1].y);
            //     cairo_line_to(cr,lb[i*VBARNUMS+j].x, lb[i*VBARNUMS+j].y);
            // }

            // // cairo_move_to(cr,ori.h,ori.v);
            // cairo_stroke(cr);
        }
    }
    free(lb);

    // 
    /* Write output and clean up */
    cairo_surface_write_to_png (surface, "m0.png");
    cairo_destroy (cr);
    cairo_surface_destroy (surface);

    return 0;
}
