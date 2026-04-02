#include <cairo/cairo.h>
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

void draw0(cairo_t *cr, pos_t *p1, pos_t *p2, pos_t *p3, col_t *col)
{
    cairo_set_source_rgb(cr, col->r, col->g, col->b);
    cairo_move_to (cr, p1->x, p1->y);
    cairo_line_to (cr, p2->x, p2->y);
    cairo_line_to (cr, p3->x, p3->y);
    cairo_close_path(cr);
    cairo_set_line_width (cr, LWID);
    cairo_stroke (cr);
    return;
}

int main (int argc, char *argv[])
{
    cairo_surface_t *surface = cairo_image_surface_create (CAIRO_FORMAT_ARGB32, CW, CH);
    cairo_t *cr = cairo_create (surface);
    cairo_rectangle (cr, 0, 0, CW, CH);
    cairo_set_source_rgba (cr, 0, 0, 0, 0.95); /*  final number is alpha, 1.0 is opaque */
    cairo_fill (cr);

    pos_t p1= {.x=10, .y=10};
    pos_t p2= {.x=70, .y=30};
    pos_t p3= {.x=10, .y=50};
    col_t col={.r=.9, .g=.9, .b=.9};

    draw0(cr, &p1, &p2, &p3, &col);

    cairo_destroy (cr);
    cairo_surface_write_to_png (surface, "tri0.png");
    cairo_surface_destroy (surface);

    return 0;
}
