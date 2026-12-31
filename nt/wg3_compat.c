/* Worldgroup 3.x NT compatibility wrappers for MajorBBS 6.x / WG2 DOS modules. */
#include "gcomm.h"
#include "majorbbs.h"
#include "dfaapi.h"

#ifdef __cplusplus
extern "C" {
#endif

static char gcr_scratch[4096];

/* Open a Btrieve database through the Worldgroup 3.x NT DFA layer. */
DFAFILE *opnbtv(char *fn, int sz) { return dfaOpen(fn, sz, NULL); }
/* Open a mirrored Btrieve database through the NT DFA layer. */
DFAFILE *omdbtv(char *fn, int sz, int mode) { (void)mode; return dfaOpen(fn, sz, NULL); }
/* Select the DFA block for subsequent Btrieve operations. */
void setbtv(DFAFILE *fp) { dfaSetBlk(fp); }
/* Restore the previously selected DFA block. */
void rstbtv(void) { dfaRstBlk(); }
/* Return the absolute position of the currently selected record. */
long absbtv(void) { return dfaAbs(); }
/* Try to fetch the record at an absolute position using the given key. */
int aabbtv(void *buf, long pos, int key) { return dfaAcqAbs(buf, pos, key); }
/* Update the current DFA record from the supplied buffer. */
void updbtv(void *buf) { dfaUpdate(buf); }
/* Insert a new fixed-length record through DFA. */
void insbtv(void *buf) { dfaInsert(buf); }
/* Delete the current record through DFA. */
void delbtv(void) { dfaDelete(); }
/* Close the DFA block that backs an open Btrieve file. */
void clsbtv(DFAFILE *fp) { dfaClose(fp); }
/* Low-level acquire wrapper matching DOS obtbtv(). */
int obtbtv(void *recptr, void *key, int keynum, int obtopt) {
    return dfaAcqLock(recptr, key, (SHORT)keynum, (USHORT)obtopt, 0);
}
/* Low-level query wrapper matching DOS qrybtv(). */
int qrybtv(void *key, int keynum, int qryopt) {
    return dfaQuery(key, (SHORT)keynum, (USHORT)qryopt);
}
/* Low-level query next/previous wrapper matching DOS qnpbtv(). */
int qnpbtv(int getopt) {
    return dfaQueryNP((USHORT)getopt);
}
/* Read the current record into the supplied buffer (or scratch buffer if NULL). */
void gcrbtv(void *buf, int knum) { dfaAbsRec(buf != NULL ? buf : (void *)gcr_scratch, knum); }
/* Fetch the record at an absolute position through DFA. */
void gabbtv(void *buf, long pos, int key) { dfaGetAbs(buf, pos, key); }

#ifdef __cplusplus
}
#endif
