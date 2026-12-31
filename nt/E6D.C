/* E6D.C: Worldgroup 3.x NT port of Phantasia (EWEPNT.DLL). */
#include "phant_nt.h"


/* ---- part05[SEG6_OBJECT=15,__BORLANDC__=1024]: types and declarations ---- */


char * far _loadds format_registration(long n);
char * far _loadds module_registration(void);
char * far _loadds format_registration(long n);
/* addresses first named by part05[SEG6_OBJECT=15,__BORLANDC__=1024]: declared with its types */
extern char near registration_alphabet[16];

/* 6:17CE  (part05[SEG6_OBJECT=15,__BORLANDC__=1024]) */
/*
 * Return the module's existing registration text for the host.
 */
char * far _loadds module_registration(void)
{
    registration_alphabet[0] = '6';
    registration_alphabet[1] = 'A';
    registration_alphabet[2] = '2';
    registration_alphabet[3] = '4';
    registration_alphabet[4] = '3';
    registration_alphabet[5] = 'F';
    registration_alphabet[6] = 'D';
    registration_alphabet[7] = '1';
    registration_alphabet[8] = '9';
    registration_alphabet[9] = 'E';
    registration_alphabet[10] = 'B';
    registration_alphabet[11] = '5';
    registration_alphabet[12] = '8';
    registration_alphabet[13] = 'C';
    registration_alphabet[14] = '0';
    registration_alphabet[15] = '7';
    return format_registration(atol(bturno));
}

/* 6:183E  (part05[SEG6_OBJECT=15,__BORLANDC__=1024]) */
/*
 * Format the module's existing registration text.
 * Retain the original writable literal and its explicit trailing NUL (sic).
 */
char * far _loadds format_registration(long n)
{
    static char p[10] = "        ";

    p[0] = registration_alphabet[(int)(n >> 28) & 15];
    p[1] = registration_alphabet[(int)(n >> 24) & 15];
    p[2] = registration_alphabet[(int)(n >> 20) & 15];
    p[3] = registration_alphabet[(int)(n >> 16) & 15];
    p[4] = registration_alphabet[(int)(n >> 12) & 15];
    p[5] = registration_alphabet[(int)(n >> 8) & 15];
    p[6] = registration_alphabet[(int)(n >> 4) & 15];
    p[7] = registration_alphabet[(int)(n >> 2) & 15];
    return p;
}

/* data segment 15, offset 0000 */
char near registration_alphabet[16] = {0};
