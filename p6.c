// p6.c: p5.c's layout fed by gl2.c's idea of reading a text outline.
// Usage: ./p6 OUTPUT.png [OUTLINE.txt]     (outline defaults to llm.roadmap)
//
// The outline is groups of lines separated by blank lines or # comments. The first line
// of each group is the heading, the rest are its subheadings, as many as you like.
// Odd groups have the heading on the left, even groups on the right.
// All blocks are as high as the one with most subheadings needs, the others spread theirs out.
#define _GNU_SOURCE
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <pango/pangocairo.h>

#define CW 480 // canvas width
#define ROWH 52.5 // minimum height of a subheading row, same as p5.c. Box sizes depend on it
#define MINROWS 2 // minimum block height, in ROWH's, so that the heading has room
#define TMAR 20 // margins of the grey drawable within each block
#define BMAR 10
#define LMAR 10
#define RMAR 10
#define ITM 6 // inner margins, between grid points and boxes
#define IBM 6
#define ILM 8
#define IRM 8
#define LWID 1 // linewidth
#define TXM 4 // text margin inside box
#define DOTGAP 10 // from heading box to the dot where the joining curve starts
#define GBUF 8

#define FONT "FS Albert"
#define FONTSZ 12 // points, shrunk as necessary for the text to fit its box
#define MINFONTSZ 5

#define DEFOUTLINE "llm.roadmap"

typedef struct /* pos_t */
{
    float x, y;
} pos_t;

typedef struct /* afma_t */
{
    float xx, xy;
    float yx, yy;
    float x0, y0;
} afma_t;

typedef struct /* grp_t: one heading, w[0], and its subheadings, w[1] to w[n-1] */
{
    char **w;
    int n, bf;
} grp_t;

typedef struct /* outl_t: the whole outline */
{
    grp_t *g;
    int n, bf;
} outl_t;

typedef struct /* blk_t: a laid out block */
{
    pos_t *lb; // grid points: 5 columns by rows+1, columns run right to left if mirrored
    int rows;
    pos_t top, bot; // middle of heading box's top and bottom edges
} blk_t;

static void *xrealloc(void *p, size_t sz)
{
    p=realloc(p, sz);
    if(p==NULL) {
        perror("realloc");
        exit(EXIT_FAILURE);
    }
    return p;
}

static void addgrp(outl_t *o)
{
    if(o->n == o->bf) {
        o->bf += GBUF;
        o->g=xrealloc(o->g, o->bf*sizeof(grp_t));
    }
    o->g[o->n++]=(grp_t){NULL, 0, 0};
}

static void addline(grp_t *g, const char *s)
{
    if(g->n == g->bf) {
        g->bf += GBUF;
        g->w=xrealloc(g->w, g->bf*sizeof(char*));
    }
    g->w[g->n]=strdup(s);
    if(g->w[g->n++]==NULL) {
        perror("strdup");
        exit(EXIT_FAILURE);
    }
}

static outl_t readoutline(const char *fn)
{
    outl_t o={NULL, 0, 0};
    char *line=NULL;
    size_t cap=0;
    ssize_t len;
    int ingrp=0;

    FILE *fp=fopen(fn, "r");
    if(fp==NULL) {
        perror(fn);
        exit(EXIT_FAILURE);
    }
    while((len=getline(&line, &cap, fp)) != -1) {
        while(len>0 && strchr(" \t\r\n", line[len-1])) // smash newline and any trailing space
            line[--len]='\0';
        char *s=line+strspn(line, " \t");
        if(*s=='\0' || *s=='#') {
            ingrp=0;
            continue;
        }
        if(!ingrp)
            addgrp(&o);
        ingrp=1;
        addline(o.g+o.n-1, s);
    }
    free(line);
    fclose(fp);
    return o;
}

static void freeoutline(outl_t *o)
{
    int i, j;
    for(i=0;i<o->n;++i) {
        for(j=0;j<o->g[i].n;++j)
            free(o->g[i].w[j]);
        free(o->g[i].w);
    }
    free(o->g);
}

static pos_t *afapply(const afma_t *m, const pos_t *p, const int sz)
{
    int i;
    pos_t *newp=xrealloc(NULL, sz*sizeof(pos_t));

    for(i=0;i<sz;++i) {
        newp[i].x = m->xx*p[i].x + m->xy*p[i].y + m->x0;
        newp[i].y = m->yx*p[i].x + m->yy*p[i].y + m->y0;
    }
    return newp;
}

/* the grid points of an unmirrored block sitting at the top of the canvas */
static pos_t *gridpts(int rows, float hbarsz)
{
    int i, j;
    float v[5]={-1, -0.333, 0, 0.333, 1};
    float dwh=(CW-LMAR-RMAR)/2.; // half the drawable's width
    pos_t *lb=xrealloc(NULL, (rows+1)*5*sizeof(pos_t));

    for(i=0;i<rows+1;++i)
        for(j=0;j<5;++j) {
            lb[i*5+j].x = LMAR+dwh + v[j]*dwh;
            lb[i*5+j].y = TMAR + i*hbarsz;
        }
    return lb;
}

/* text is left aligned and vertically centred, in the biggest font size that fits */
static void drw_my_txt(cairo_t *cr, const char *w, float x, float y, float wid, float hei)
{
    int tw, th;
    double sz;
    PangoLayout *layout = pango_cairo_create_layout(cr);
    PangoFontDescription *desc = pango_font_description_from_string(FONT);

    pango_layout_set_text(layout, w, -1);
    pango_layout_set_width(layout, wid * PANGO_SCALE);
    pango_layout_set_wrap(layout, PANGO_WRAP_WORD);
    pango_layout_set_line_spacing(layout, .8);

    for(sz=FONTSZ; ; sz-=.5) {
        pango_font_description_set_size(desc, sz * PANGO_SCALE);
        pango_layout_set_font_description(layout, desc);
        pango_layout_get_pixel_size(layout, &tw, &th);
        if(tw<=wid && th<=hei)
            break;
        if(sz<=MINFONTSZ) {
            fprintf(stderr, "Warning: \"%s\" does not fit its box.\n", w);
            break;
        }
    }
    pango_font_description_free(desc);

    cairo_set_source_rgb(cr, 0.8, 0.0, 0.2);
    cairo_move_to(cr, x, y + (hei-th)/2);
    pango_cairo_show_layout(cr, layout);
    g_object_unref(layout);
}

/* xa and xb are the grid lines either side, in any order. This is what lets
 * the same code draw both normal and mirrored blocks */
static void drawbox(cairo_t *cr, float xa, float xb, float y0, float y1, const char *w)
{
    float x0=fminf(xa, xb)+ILM, x1=fmaxf(xa, xb)-IRM;

    cairo_set_source_rgb(cr, 0.85, 0.5, 0.65);
    cairo_set_line_width(cr, LWID);
    cairo_rectangle(cr, x0, y0, x1-x0, y1-y0);
    cairo_stroke(cr);
    drw_my_txt(cr, w, x0+TXM, y0, x1-x0-2*TXM, y1-y0);
}

/* blkh is the height of the grey drawable, the same for all blocks */
static blk_t drawblock(cairo_t *cr, const grp_t *g, float ytop, float blkh, int mirrored)
{
    int i, j, nsub=g->n-1;
    blk_t b;
    b.rows = nsub>1 ? nsub : 1;
    float hbarsz=blkh/b.rows;

    afma_t m = {
        mirrored ? -1 : 1, 0,
        0, 1,
        mirrored ? CW : 0, ytop
    };
    pos_t *lb0=gridpts(b.rows, hbarsz);
    pos_t *lb=b.lb=afapply(&m, lb0, (b.rows+1)*5);
    free(lb0);

    // the grey drawable
    cairo_rectangle(cr, LMAR, lb[0].y, CW-LMAR-RMAR, blkh);
    cairo_set_source_rgba(cr, .2, .2, .2, .95);
    cairo_fill(cr);

    // dot placements
    cairo_set_source_rgba(cr, 0.65, 0.8, 0.45, 0.6);
    for(i=0;i<b.rows+1;i++)
        for(j=0;j<5;j++) {
            if(j==2)
                continue; // don't draw the middle point.
            cairo_arc(cr, lb[i*5+j].x, lb[i*5+j].y, 2, 0, 2 * M_PI);
            cairo_fill(cr);
        }

    // heading, ROWH high and centred on the block
    float ymid=lb[0].y + blkh/2;
    b.top.x = b.bot.x = (lb[0].x+lb[1].x)/2;
    b.top.y = ymid-ROWH/2;
    b.bot.y = ymid+ROWH/2;
    drawbox(cr, lb[0].x, lb[1].x, b.top.y, b.bot.y, g->w[0]);

    // subheadings, and a line to each one from the heading
    float dir = mirrored ? -1 : 1;
    for(i=0;i<nsub;i++) {
        float y=lb[i*5].y + hbarsz/2; // middle of the row
        drawbox(cr, lb[3].x, lb[4].x, y-ROWH/2+ITM, y+ROWH/2-IBM, g->w[i+1]);
        cairo_set_source_rgba(cr, 0.95, 0.1, 0.85, 0.7);
        cairo_move_to(cr, lb[1].x-dir*IRM, ymid);
        cairo_line_to(cr, lb[3].x+dir*ILM, y);
        cairo_stroke(cr);
    }
    return b;
}

/* curve from under one heading to over the next. Works in both directions */
static void joingrp(cairo_t *cr, const blk_t *a, const blk_t *b)
{
    float y0=a->bot.y+DOTGAP, y1=b->top.y-DOTGAP;

    cairo_set_source_rgba(cr, 0.95, 0.1, 0.85, 0.7);
    cairo_set_line_width(cr, LWID);
    cairo_arc(cr, a->bot.x, y0, 4, 0, 2*M_PI);
    cairo_fill(cr);
    cairo_arc(cr, b->top.x, y1, 4, 0, 2*M_PI);
    cairo_fill(cr);

    // control points are at the bottom of the first drawable and the top of the second
    cairo_move_to(cr, a->bot.x, y0);
    cairo_curve_to(cr, a->bot.x, a->lb[a->rows*5].y,
                       b->top.x, b->lb[0].y,
                       b->top.x, y1);
    cairo_stroke(cr);
}

int main (int argc, char *argv[])
{
    if(argc!=2 && argc!=3) {
        fprintf(stderr, "Usage: %s OUTPUT.png [OUTLINE.txt]\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    const char *fn = argc==3 ? argv[2] : DEFOUTLINE;
    int i;

    outl_t o=readoutline(fn);
    if(o.n==0) {
        fprintf(stderr, "No headings found in %s\n", fn);
        exit(EXIT_FAILURE);
    }

    // the group with most subheadings decides the height of all blocks
    int maxrows=MINROWS;
    for(i=0;i<o.n;++i)
        if(o.g[i].n-1 > maxrows)
            maxrows=o.g[i].n-1;
    float blkh=maxrows*ROWH;
    float pitch=TMAR+blkh+BMAR; // from the top of one block to the next

    cairo_surface_t *surface = cairo_image_surface_create (CAIRO_FORMAT_ARGB32, CW, ceilf(o.n*pitch));
    cairo_t *cr = cairo_create (surface);
    cairo_set_source_rgba (cr, 0, 0, 0, 0.95); /*  final number is alpha, 1.0 is opaque */
    cairo_paint (cr);

    blk_t *b=xrealloc(NULL, o.n*sizeof(blk_t));
    for(i=0;i<o.n;++i)
        b[i]=drawblock(cr, o.g+i, i*pitch, blkh, i%2);
    // curves go last, because they cross from one drawable to the next
    for(i=1;i<o.n;++i)
        joingrp(cr, b+i-1, b+i);

    /* Write output and clean up */
    cairo_status_t status = cairo_surface_write_to_png (surface, argv[1]);
    if(status != CAIRO_STATUS_SUCCESS)
        fprintf(stderr, "Could not write %s: %s\n", argv[1], cairo_status_to_string(status));
    else
        printf("%i groups from %s drawn in %s\n", o.n, fn, argv[1]);

    cairo_destroy (cr);
    cairo_surface_destroy (surface);
    for(i=0;i<o.n;++i)
        free(b[i].lb);
    free(b);
    freeoutline(&o);

    return status==CAIRO_STATUS_SUCCESS ? EXIT_SUCCESS : EXIT_FAILURE;
}
