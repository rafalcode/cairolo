/* an exercise in getline: this is the original example from the man pages
 * note that getline() does look quite convenient, because the line's memory need not
 * be explicitly allocated
 */
// following line is necessary to avoid getline implicitly call without explicitly library include.
#define  _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>
#include <stdbool.h>
#define GBUF 5

#define CONDREALLOC0(x, b, c, a, t) \
    if ((x) >= ((b)-1)) { \
        (b) += (c); \
        (a) = realloc((a), (b)*sizeof(t)); \
    }

#define CONDREALLOC(x, b, c, a, t, a2, t2); \
    if((x)>=((b)-1)) { \
        (b) += (c); \
        (a)=realloc((a), (b)*sizeof(t)); \
        (a2)=realloc((a2), (b)*sizeof(t2)); \
        for(i=((b)-(c));i<(b);++i) { \
            ((a)[i]) = NULL; \
            ((a2)[i]) = 0; \
        } \
    }

typedef struct /* larr_t */
{
    char **l;
    size_t *lz;
    int lbf;
    int asz;
} larr_t;

typedef struct /* av_c */
{
    int vbf, vsz, *v;
} av_c;

void prtdbg(larr_t *la)
{
    int i;
    printf("No. of lines read using getline() is %i\n", la->asz); 
    for(i=0;i<la->asz;++i) {
        printf("LZ=%zu, LINEITSELF=%s", la->lz[i], la->l[i]); 
        printf("\n"); // just to prove that newline were smashed.
    }
}

av_c *crea_avc(int vbf)
{
    av_c *avc = malloc(sizeof(av_c));
    avc->vbf = vbf;
    avc->v = malloc(avc->vbf * sizeof(int));
    avc->vsz = 0;
    return avc;
}

void condrea_avc(av_c *avc)
{
    CONDREALLOC0(avc->vsz, avc->vbf, GBUF, avc->v, int);
}

void norm_avc(av_c *avc)
{
    avc->v = realloc(avc->v, avc->vsz * sizeof(int));
}

void free_avc(av_c *avc)
{
    free(avc->v);
    free(avc);
}

av_c *prtdbg2(larr_t *la)
{
    int i, goodl = 0;
    int prev_skipped = 1;
    av_c *avc = crea_avc(GBUF);

    printf("No. of lines read using getline() is %i\n", la->asz);

    for (i = 0; i < la->asz; ++i) {
        if (('#' == la->l[i][0]) || ('\0' == la->l[i][0])) {
            prev_skipped = 1;
            continue;
        }

        goodl++;

        if (prev_skipped) {
            condrea_avc(avc);
            avc->v[avc->vsz++] = i;
            printf("run starts at %i\n", i);
        }

        prev_skipped = 0;
    }

    norm_avc(avc);
    printf("goodl=%i, runs found=%i\n", goodl, avc->vsz);
    return avc;
}

larr_t *slurplines(char *fn)
{
    FILE *stream;
    // char *line = NULL;
    size_t len = 0;
    int i;

    stream = fopen(fn, "r");
    if (stream == NULL) {
        perror("fopen");
        exit(EXIT_FAILURE);
    }

    larr_t *la=malloc(sizeof(larr_t));
    la->lbf=GBUF;
    la->asz=0;
    la->l=malloc(la->lbf*sizeof(char*)); // does need this, yes, though later it won't be free'd
    la->lz=malloc(la->lbf*sizeof(size_t)); // does need this, yes, though later it won't be free'd
    for(i=0;i<la->lbf;++i) {
        la->lz[i]=0;
        la->l[i]=NULL;
    }

    while ((la->lz[la->asz] = getline(la->l+la->asz, &len, stream)) != -1) {
        // nread is number of returned characters
        CONDREALLOC(la->asz, la->lbf, GBUF, la->l, char*, la->lz, size_t);
        // printf("Retrieved line of length (returned val method): %zu\n", nread);
        // printf("Retrieved line of length (strlen method): %zu\n", strlen(line));
        // fwrite(line, nread, 1, stdout);
        if(la->l[la->asz][la->lz[la->asz]-1]=='\n') // check the newline
            la->l[la->asz][la->lz[la->asz]-1]='\0'; // smash the newline, of course you could save a byte and reallocate, etc. etc.
        la->asz++;
    }

    /* now to see if normalise works */
    for(i=la->asz;i<la->lbf;++i)
        free(la->l[i]);
    la->l=realloc(la->l, la->asz*sizeof(char*)); // normalize
    la->lz=realloc(la->lz, la->asz*sizeof(size_t)); // normalize

    /* Ok that's it */
    fclose(stream);
    return la;
}

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    int i, j;

    larr_t *la=slurplines(argv[1]);

    printf("asz=%i\n", la->asz); 
    av_c *av=prtdbg2(la);
    int first= av->v[0];
    int chunksz=av->v[1] - first;
    for(i=0;i<av->vsz;++i) {
        for(j=0;j<chunksz-1;++j) 
            printf("%s ", la->l[av->v[i]+j]);
        printf("\n"); 
    }

    /* and now to free */
    for(i=0;i<la->asz;++i)
        free(la->l[i]);
    free(la->l);
    free(la->lz);
    free(la);
    free_avc(av);

    exit(EXIT_SUCCESS);
}
