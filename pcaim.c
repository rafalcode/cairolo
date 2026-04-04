#include <stdlib.h>
#include <math.h>
#include <pango/pangocairo.h>

#define CWID 640
#define CHEI 480
#define RADIUS 100
#define N_WORDS 5
#define FONT "FS Albert 14"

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

    cairo_save(cr);

    cairo_set_source_rgb(cr, 0.8, 0.0, 0.2);

    /* x, y is the top-left corner of the text — exactly like a rectangle */
    cairo_move_to(cr, x, y);
    pango_cairo_show_layout(cr, layout);

    cairo_restore(cr);

    g_object_unref(layout);
}

static void drw_my_txt0(cairo_t *cr, char *w)
{
    PangoLayout *layout;
    PangoFontDescription *desc;
    int i;

    /* Center coordinates on the middle of the region we are drawing */
    cairo_translate (cr, CWID/2., CHEI/4.); // using translate is a cheat
    /* Create a PangoLayout, set the font and text */
    layout = pango_cairo_create_layout (cr);

    desc = pango_font_description_from_string(FONT);
    pango_layout_set_font_description (layout, desc);
    pango_font_description_free (desc);

    int width=0, height=0;
    float red;

    pango_layout_set_text (layout, w, -1);
    cairo_save (cr);

    /* Gradient from red at angle == 60 to blue at angle == 240 */
    red   = 0.8;
    cairo_set_source_rgb (cr, red, 0, 1.0 - red);

    pango_cairo_update_layout (cr, layout);

    pango_layout_get_size (layout, &width, &height);
    printf("W:%i H:%i\n", width, height); 

    /// cairo position point:
    float crpospt[2]={0,0};
    crpospt[0] = -((float)width / PANGO_SCALE)/2.;
    crpospt[1] = -((float)height / PANGO_SCALE)/2.;
    cairo_move_to (cr, crpospt[0], crpospt[1]);
    pango_cairo_show_layout (cr, layout);
    cairo_restore (cr);

    /* free the layout object: docs adamant about using g_object_unref */
    g_object_unref(layout);
}

int main (int argc, char **argv)
{
    if (argc != 2) {
        printf("Usage: ./pcaim OUTPUT_FILENAME\n");
        exit(EXIT_FAILURE);
    }

    char *filename;
    filename = argv[1];

    cairo_surface_t *surface = cairo_image_surface_create (CAIRO_FORMAT_ARGB32, CWID, CHEI);

    cairo_t *cr = cairo_create (surface);
    cairo_set_source_rgb (cr, 1.0, 1.0, 1.0);
    cairo_paint(cr);

    /* His is our main function */
    /// char *w="2 Copies";
    // char *w="nos sobran\nlos motivos\ny\ntodavía\nmás";
    char *w="planning\nstage";
    drw_my_txt(cr, w, 60, 30, 50);

    /*  destroying a cairo context causes all the info collected in it to be written onto the surface */
    cairo_destroy(cr);

    cairo_status_t status = cairo_surface_write_to_png (surface, filename);
    cairo_surface_destroy (surface);

    if (status != CAIRO_STATUS_SUCCESS) {
        printf("Cairo seems to have failed '%s'\n", filename);
        exit(EXIT_FAILURE);
    }
    return 0;
}
