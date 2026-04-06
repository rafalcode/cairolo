// comes from merging parts of pcaim.c with m4.c
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <pango/pangocairo.h>
// #include <cairo/cairo.h>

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
#define LWID 1 // linewidth
#define LSTM 2 // left side text margin

#define HBARNUMS 4
// #define VBARNUMS 5 // well 5 is hard coded. A central line and two columns either side.

#define FONT "FS Albert 12"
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

static void drw_my_txt(cairo_t *cr, char *w, float x, float y, int widscale)
{
    PangoLayout *layout;
    PangoFontDescription *desc;

    layout = pango_cairo_create_layout(cr);

    desc = pango_font_description_from_string(FONT);
    pango_layout_set_font_description(layout, desc);
    pango_font_description_free(desc);

    pango_layout_set_text(layout, w, -1);
    pango_layout_set_width(layout, widscale * PANGO_SCALE);
    pango_layout_set_wrap(layout, PANGO_WRAP_WORD);  /* or PANGO_WRAP_CHAR */
    pango_layout_set_line_spacing(layout, .8);

    cairo_save(cr);

    cairo_set_source_rgb(cr, 0.8, 0.0, 0.2);

    /* x, y is the top-left corner of the text — exactly like a rectangle */
    cairo_move_to(cr, x, y);
    pango_cairo_show_layout(cr, layout);

    cairo_restore(cr);

    g_object_unref(layout);
}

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

void drawset(cairo_t *cr, pos_t *lb, float hbarsz, char **w)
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
    cairo_set_line_width(cr, LWID);
    float xext= lb[1].x - lb[0].x -ILM-IRM;
    float yext= lb[5].y - lb[0].y -ITM-IBM;
    for(i=0;i<HBARNUMS;i++) {
        for(j=0;j<5;j++) {
            if(j==2)
                continue;
            else if(j==3) {
                cairo_move_to(cr, lb[i*5+j].x+ILM, lb[i*5+j].y+ITM);
                cairo_line_to(cr, lb[i*5+j+1].x-IRM, lb[i*5+j+1].y+ITM);
                cairo_line_to(cr, lb[(i+1)*5+j+1].x-IRM, lb[(i+1)*5+j+1].y-IBM);
                cairo_line_to(cr, lb[(i+1)*5+j].x+ILM, lb[(i+1)*5+j].y-IBM);
                cairo_close_path(cr);
                cairo_stroke(cr);
                drw_my_txt(cr, w[i+1], lb[i*5+j].x+ILM+LSTM, lb[i*5+j].y+ITM, 50);
            } else if((j==0) & (i==1)){
                cairo_move_to(cr, lb[i*5+j].x+ILM, lb[i*5+j].y+hbarsz/2);
                cairo_line_to(cr, lb[i*5+j+1].x-IRM, lb[i*5+j+1].y+hbarsz/2);
                cairo_line_to(cr, lb[(i+2)*5+j+1].x-IRM, lb[(i+2)*5+j+1].y-hbarsz/2);
                cairo_line_to(cr, lb[(i+2)*5+j].x+ILM, lb[(i+2)*5+j].y-hbarsz/2);
                cairo_close_path(cr);
                // text
                drw_my_txt(cr, w[0], lb[i*5+j].x+ILM+LSTM, lb[i*5+j].y+hbarsz/2, 50);
            }
        }
    }
}


void joingrp(cairo_t *cr, pos_t *lb, pos_t *nlb, float hbarsz, char **w)
{
    // points 
    float xmid0= (lb[1].x - lb[0].x)/2 +LMAR;
    cairo_arc(cr, xmid0, lb[3*5].y-hbarsz/2+BMAR, 4, 0, 2*M_PI);
    cairo_fill(cr);

    float xmid2= nlb[1].x + (nlb[0].x - nlb[1].x)/2;
    cairo_arc(cr, xmid2, nlb[1*5].y+hbarsz/2-BMAR, 4, 0, 2*M_PI);
    cairo_fill(cr);

    // line
    // cairo_move_to(cr, xmid0, lb[3*5].y-hbarsz/2+BMAR);
    // cairo_line_to(cr, xmid2,
    //         nlb[1*5].y+hbarsz/2-BMAR);
    cairo_move_to(cr, xmid0, lb[3*5].y-hbarsz/2+BMAR);
    cairo_curve_to(cr, xmid0, lb[4*5].y,
                       xmid2, nlb[0*5].y,
                       xmid2, nlb[1*5].y+hbarsz/2-10);
    cairo_stroke(cr);
}


void lineset(cairo_t *cr, pos_t *lb, float hbarsz)
{
    int i;
    cairo_set_source_rgba(cr, 0.95, 0.1, 0.85, 0.7);
    cairo_set_line_width(cr, LWID);
    for(i=0;i<HBARNUMS;i++) {
        cairo_move_to(cr, lb[2*5+1].x-ILM, lb[2*5+1].y);
        cairo_line_to(cr, lb[i*5+3].x+ILM, lb[i*5+3].y + hbarsz/2);
        cairo_close_path(cr);
    }
    cairo_stroke(cr);
}


void drawsetr(cairo_t *cr, pos_t *lb, float hbarsz, char **w)
{
    // this is for the lower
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
    cairo_set_line_width(cr, LWID);
    float xext= lb[1].x - lb[0].x -ILM-IRM;
    float yext= lb[5].y - lb[0].y -ITM-IBM;
    for(i=0;i<HBARNUMS;i++) {
        for(j=0;j<5;j++) {
            if(j==2)
                continue;
            else if(j==3) {
                cairo_move_to(cr, lb[i*5+j].x-ILM, lb[i*5+j].y+ITM);
                cairo_line_to(cr, lb[i*5+j+1].x+IRM, lb[i*5+j+1].y+ITM);
                cairo_line_to(cr, lb[(i+1)*5+j+1].x+IRM, lb[(i+1)*5+j+1].y-IBM);
                cairo_line_to(cr, lb[(i+1)*5+j].x-ILM, lb[(i+1)*5+j].y-IBM);
                cairo_close_path(cr);
                cairo_stroke(cr);
                drw_my_txt(cr, w[i+1], lb[i*5+j+1].x+ILM+LSTM, lb[i*5+j+1].y+ITM, 50);
            } else if((j==0) & (i==1)){
                cairo_move_to(cr, lb[i*5+j].x-ILM, lb[i*5+j].y+hbarsz/2);
                cairo_line_to(cr, lb[i*5+j+1].x+IRM, lb[i*5+j+1].y+hbarsz/2);
                cairo_line_to(cr, lb[(i+2)*5+j+1].x+IRM, lb[(i+2)*5+j+1].y-hbarsz/2);
                cairo_line_to(cr, lb[(i+2)*5+j].x-ILM, lb[(i+2)*5+j].y-hbarsz/2);
                cairo_close_path(cr);
                // text
                drw_my_txt(cr, w[0], lb[i*5+j+1].x+ILM+LSTM, lb[i*5+j+1].y+hbarsz/2, 50);
            }
        }
    }
}

void linesetr(cairo_t *cr, pos_t *lb, float hbarsz)
{
    int i;
    cairo_set_source_rgba(cr, 0.95, 0.1, 0.85, 0.7);
    cairo_set_line_width(cr, LWID);
    for(i=0;i<HBARNUMS;i++) {
        cairo_move_to(cr, lb[2*5+1].x+ILM, lb[2*5+1].y);
        cairo_line_to(cr, lb[i*5+3].x-IRM, lb[i*5+3].y + hbarsz/2);
        cairo_close_path(cr);
    }
    cairo_stroke(cr);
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
    char *w[5]={"Planning\nStage", "Part A", "Part B", "Part C", "Part D"};

    int totpoints = (1+HBARNUMS)*5;
    pos_t *lb = rsv2lo2(v, hbarsz, dwh, cnt, dtl, totpoints);
    drawset(cr, lb, hbarsz, w);
    lineset(cr, lb, hbarsz);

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
    drawsetr(cr, nlb, hbarsz, w);
    linesetr(cr, nlb, hbarsz);

    joingrp(cr, lb, nlb, hbarsz, w);

    free(lb);
    free(nlb);
    free(ndtl0);

    /* Write output and clean up */
    cairo_surface_write_to_png (surface, "p5.png");
    cairo_destroy (cr);
    cairo_surface_destroy (surface);

    return 0;
}

