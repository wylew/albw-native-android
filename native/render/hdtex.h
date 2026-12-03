/* HD texture packs (render/hdtex.c) */
#pragma once
#include <stddef.h>
#include <stdint.h>
uint64_t hdtex_cityhash64(const void *data, size_t len);   /* CityHash64 v1.1 */
int hdtex_active(void);            /* enabled and a pack with at least one texture */
int hdtex_enabled(void);
void hdtex_set_enabled(int on);
void hdtex_rescan(void);           /* re-read the textures folder (after an import) */
const char *hdtex_status(void);    /* "538 HD textures" / "no pack installed" */
const char *hdtex_root(void);      /* the textures folder */
/* 1: the HD image (RGBA, bottom row first) in *px, *pw x *ph; 0: being decoded (ask again after
 * hdtex_poll returns 1); -1: no replacement */
int hdtex_get(uint64_t hash, int w, int h, int fmt, const uint8_t **px, int *pw, int *ph);
int hdtex_poll(void);              /* GL thread, once per frame */
/* disk cache of decoded images (LZ4): on / off (off deletes it), "312 / 538, 210 MB (building)" */
void hdtex_set_cache(int on);
void hdtex_configure(int enabled, int cache);   /* both settings at start */
const char *hdtex_cache_status(void);
/* hdtex_fix.c: repairs a decoded pack image (RGBA, bottom row first) with a known mistake, in
 * place; the number of fixes applied (0: none known, or not the broken image) */
int hdtex_fix_apply(uint64_t hash, int w, int h, int fmt, uint8_t *px, int pw, int ph);
/* a fix that rebuilds glyphs from the game's own texture (FILL) wants its original: render.c hands
 * the raw texture over at upload (decoded and kept here, keyed by hash); the fixes read it */
int hdtex_fix_wants_original(uint64_t hash, int w, int h, int fmt);
void hdtex_set_original(uint64_t hash, int w, int h, int fmt, const void *raw);
const uint8_t *hdtex_original_rgba(uint64_t hash, int w, int h, int fmt);   /* RGBA, bottom row first, or NULL */
