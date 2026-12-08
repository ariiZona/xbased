/*
 * xbased native core — a Chihiro game's image as its DIMM board holds it
 * (dimm.c): the disc's encrypted file, decrypted as it's read. Each
 * 8-byte block decrypts on its own, so nothing but the key is kept: no
 * copy of the image in memory or on disk.
 */
#ifndef NATIVE_ARCADE_DIMM_H
#define NATIVE_ARCADE_DIMM_H

#include "native/arcade/pic.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct NcDimm NcDimm;

/* g's image k names, k's key (g stays the caller's, open while this is) */
NcDimm *nc_dimm_open(NcGdrom *g, const NcArcKey *k);
void nc_dimm_close(NcDimm *d);
uint64_t nc_dimm_size(const NcDimm *d);
/* len bytes at off, decrypted; zeros past the image's end. Any thread. */
bool nc_dimm_read(NcDimm *d, uint64_t off, void *buf, size_t len);

#ifdef __cplusplus
}
#endif

#endif
