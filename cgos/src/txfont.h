/* V210TEX: what the five sizes of the letters of maths (txfont_15.c ... txfont_28.c) and tex.c share. Asked for by tex.c alone */
#pragma once
#include <stdint.h>
#include <stdbool.h>
#include "texfont.h"
typedef struct { uint16_t at; int8_t x, y; uint8_t w, h, adv; } tx_glyph_t;     /* at: its first byte / 2; x, y: from the pen and the base line (down) */
/* something to draw: a letter, a line, a bracket ... x, y: its pen on the base line, or its top left corner; then w, h say how large it is */
enum { TP_LETTER, TP_FAT, TP_RULE, TP_OPEN, TP_CLOSE, TP_BRACE, TP_ENDBRACE, TP_ROOT, TP_OTHER, TP_SMALLOTHER,
       TP_CASIO, TP_BOX, TP_HERE, TP_LIT, TP_LITBOX, TP_NONE };         /* V210TEXIN: a line that is typed: Casio's own sign (w: its small one), an empty box; not drawn: the cursor's place (id: the next item's width, w: in a small line), an end of the lit run, how high its line is */
#define TP_SET 15                           /* set: the size; above it the brackets' colour, 1 to 5 */
/* FAT: a letter with thicker strokes; OTHER: a character without a letter here, id: Casio's code */
typedef struct { int16_t x, y, w, h; uint16_t id; uint8_t set, kind; } tp_t;
typedef struct { int16_t x0, y0, x1, y1; } tclip_t;     /* the panel's columns and rows that may be drawn on */
/* its size (g) with draw NULL; else those of the n things that are this size's letters are drawn, moved by x, y. set: which these are; bold: Bold Maths */
#define TX_ARGS int id, tx_glyph_t *g, tp_t const *draw, int n, int set, int x, int y, uint16_t color, tclip_t const *clip, int bold
void tx_15(TX_ARGS);
void tx_17(TX_ARGS);
void tx_19(TX_ARGS);
void tx_24(TX_ARGS);
void tx_28(TX_ARGS);
