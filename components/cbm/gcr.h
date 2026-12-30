/*
 * Disk images as GCR tracks (see gcr.c).
 */
#pragma once

#include <stdbool.h>
#include <stdint.h>

#define GCR_HALF_TRACKS     84          /* per side: tracks 1-42 and the halves between */

typedef struct gcr_disk {
    char path[256];
    bool wp, g64, mfm, mfm_dirty;
    int sides, tracks;
    uint8_t mfm_spt;                    /* MFM sectors per track (8, 9, 10) */
    uint8_t mfm_first_sec;              /* first sector ID (0 or 1) */
    uint8_t mfm_size_code;              /* N: 0=128, 1=256, 2=512, 3=1024 */
    uint16_t mfm_sec_size;              /* 128 << mfm_size_code */
    /* [side * GCR_HALF_TRACKS + half track]; track t is half track (t - 1) * 2 */
    uint8_t *track[GCR_HALF_TRACKS * 2];
    uint16_t len[GCR_HALF_TRACKS * 2];
    bool dirty[GCR_HALF_TRACKS * 2];
    uint32_t file_off[GCR_HALF_TRACKS * 2];     /* G64 */
    uint8_t *image;                     /* D64/D71/MFM: the sectors */
    uint32_t image_size;
} gcr_disk_t;

bool gcr_load(gcr_disk_t *d, const char *path);
void gcr_free(gcr_disk_t *d);
bool gcr_dirty(const gcr_disk_t *d);
bool gcr_flush(gcr_disk_t *d, uint32_t *sectors_written);
bool gcr_create(const char *path, bool d71, const char *name);
/* A sector's 256 bytes as the head reads them from the GCR now (tracks
 * 1-70: a D71's side 2 is 36-70; a G64's 1-42); false if its header or
 * data block isn't found or is bad
 */
bool gcr_read_sector(const gcr_disk_t *d, int track, int sector, uint8_t *out);
/* A track's sectors and speed zone (3: 21 sectors ... 0: 17): a D71's
 * tracks 36-70 (sides 2) are its second side's 1-35, a single-sided disk's
 * 36-42 are zone 0's
 */
int gcr_sectors(int track, int sides);
int gcr_zone(int track, int sides);
