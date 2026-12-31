/* E6B.C: Worldgroup 3.x NT port of Phantasia (EWEPNT.DLL). */
#include "phant_nt.h"


/* ---- part05[SEG6_OBJECT=13,__BORLANDC__=1024]: types and declarations ---- */

int far _loadds next_word_length(unsigned char *s);
char * far _loadds wrap_game_text(char *s, unsigned width);
int far _loadds next_word_length(unsigned char *s);
char * far _loadds center_game_text(char *s, unsigned width);
/* addresses first named by part05[SEG6_OBJECT=13,__BORLANDC__=1024]: declared with its types */

/* macros of part05[SEG6_OBJECT=13,__BORLANDC__=1024] */

/* 6:114B  (part05[SEG6_OBJECT=13,__BORLANDC__=1024]) */
/*
 * Break game text at word boundaries to fit the requested width.
 * Unsigned indices preserve the original pointer arithmetic (sic).
 */
char * far _loadds wrap_game_text(char *s, unsigned width)
{
    unsigned i = 0, start = 0, n;

    while ((n = next_word_length((unsigned char *)&s[i + start])) != 0) {
        if (i + n < width)
            i += n;
        else {
            s[start + i] = '\n';
            start += i + 1;
            i = 0;
        }
    }
    return s;
}

/* 6:11A3  (part05[SEG6_OBJECT=13,__BORLANDC__=1024]) */
/*
 * Measure the next word with its leading whitespace.
 * Keep the -Og override and the early empty-string test for Borland (sic).
 */
int far _loadds next_word_length(unsigned char *s)
{
    int i = 0, n = 0;

    if (!*s)
        return 0;
    while (isspace(s[i])) {
        if (s[i] == '\r')
            s[i] = ' ';
        n++;
        i++;
    }
    while (s[i] && !isspace(s[i++]))
        n++;
    return n;
}

/* 6:1228  (part05[SEG6_OBJECT=13,__BORLANDC__=1024]) */
/*
 * Wrap the text and center each carriage-return-delimited line.
 * Return the original local buffer despite its expired lifetime (sic).
 */
char * far _loadds center_game_text(char *s, unsigned width)
{
    char *p, *q;
    unsigned pad;
    char buf[1024];
    int done = 0, len;

    buf[0] = 0;
    wrap_game_text(s, width);
    for (p = s; !done; p = q + 1) {
        q = strchr(p, '\r');
        if (q == 0) {
            done = 1;
            q = strchr(p, 0);
        }
        len = q - p;
        pad = (width - len) >> 1;
        strcat(buf, spr("\r%*c%*.*s", pad, ' ', len, len, p));
    }
    return buf;
}
