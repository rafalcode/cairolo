#include <cairo/cairo.h>
#include <cairo/cairo-svg.h>
#include <math.h>

#define LWID 1
#define CW 80
#define CH 60

typedef struct /*col_t colour type*/
{
    float r,g,b; // must be 0 to 1
} col_t;

typedef struct /*pos_t position type*/
{
    float x,y;
} pos_t;

void draw1(cairo_t *cr, pos_t *p, col_t *col)
{
    cairo_move_to (cr, p[0].x, p[0].y);
    cairo_line_to (cr, p[1].x, p[1].y);
    cairo_line_to (cr, p[2].x, p[2].y);
    cairo_close_path(cr);

    cairo_set_source_rgb(cr, col->r, col->g, col->b);
    cairo_set_line_width (cr, LWID);
    cairo_stroke (cr);
    return;
}

void draw2(cairo_t *cr, pos_t *p, col_t *col)
{
    cairo_translate(cr, 80, 0);
    cairo_move_to (cr, p[0].x, p[0].y);
    cairo_line_to (cr, p[1].x, p[1].y);
    cairo_line_to (cr, p[2].x, p[2].y);
    cairo_close_path(cr);
    cairo_set_line_width (cr, LWID);
    cairo_set_source_rgb(cr, col->r, col->g, col->b);
    cairo_stroke (cr);
    return;
}

void draw0(cairo_t *cr, pos_t *p, col_t *col)
{
    cairo_move_to (cr, p[0].x, p[0].y);
    cairo_line_to (cr, p[1].x, p[1].y);
    cairo_line_to (cr, p[2].x, p[2].y);
    cairo_close_path(cr);
    cairo_set_line_width (cr, LWID);
    cairo_set_source_rgb(cr, col->r, col->g, col->b);
    cairo_stroke (cr);
    return;
}

int main (int argc, char *argv[])
{
    cairo_surface_t *srf = cairo_svg_surface_create("tri1.svg", CW*2, CH);
	cairo_svg_surface_restrict_to_version (srf, CAIRO_SVG_VERSION_1_2);
    cairo_t *cr = cairo_create(srf);
    cairo_rectangle (cr, 0, 0, CW*2, CH);
    cairo_set_source_rgba (cr, 0, 0, 0, 0.95); /*  final number is alpha, 1.0 is opaque */
    cairo_fill (cr);

    // pos_t p1= {.x=10, .y=10};
    // pos_t p2= {.x=70, .y=30};
    // pos_t p3= {.x=10, .y=50};
    pos_t p[3]= {{.x=10, .y=10}, {.x=70, .y=30}, {.x=10, .y=50}};
    col_t col={.r=.9, .g=.9, .b=.9};

    // draw0(cr, &p1, &p2, &p3, &col);
    // draw2(cr, p, &col);
    draw1(cr, p, &col);
    for(int i=0;i<1;++i) {
        cairo_translate(cr, CW, 0);
        draw1(cr, p, &col);
    }

    cairo_destroy(cr);
    cairo_surface_destroy(srf);

    return 0;
}
