/*
 * xbased native core — a Chihiro game's image as its DIMM board holds it
 * (dimm.h).
 */
#include "native/arcade/dimm.h"
#include "native/arcade/des.h"

#include <stdlib.h>
#include <string.h>

struct NcDimm {
    NcGdrom *g;
    NcArcDes des;
    uint32_t lba, size;     /* the image file's */
};

NcDimm *nc_dimm_open(NcGdrom *g, const NcArcKey *k)
{
    NcDimm *d = calloc(1, sizeof(*d));
    if (!d) {
        return NULL;
    }
    d->g = g;
    d->lba = k->image.lba;
    d->size = k->image.size;
    nc_arc_des_board_key(&d->des, k->key);
    return d;
}

void nc_dimm_close(NcDimm *d)
{
    free(d);
}

uint64_t nc_dimm_size(const NcDimm *d)
{
    return d->size;
}

bool nc_dimm_read(NcDimm *d, uint64_t off, void *buf, size_t len)
{
    uint8_t *out = buf, sec[16 * 2048];
    while (len) {
        if (off >= d->size) {
            memset(out, 0, len);
            return true;
        }
        /* whole sectors (their blocks whole: 2048 is 256 of them) */
        const uint64_t first = off / 2048, in = off % 2048;
        uint64_t want = in + len;
        want = want > sizeof(sec) ? sizeof(sec) : want;
        const uint64_t secs = ((uint64_t)d->size + 2047) / 2048;
        uint32_t n = (uint32_t)((want + 2047) / 2048);
        n = first + n > secs ? (uint32_t)(secs - first) : n;   /* none past the file's last */
        if (!nc_gdrom_read(d->g, d->lba + (uint32_t)first, n, sec)) {
            return false;
        }
        nc_arc_des_board_decrypt(&d->des, sec, (size_t)n * 2048);
        size_t take = (size_t)n * 2048 - (size_t)in;
        take = take > len ? len : take;
        take = off + take > d->size ? (size_t)(d->size - off) : take;
        memcpy(out, sec + in, take);
        out += take;
        off += take;
        len -= take;
    }
    return true;
}
