/* CG100+ (V210NOTES): the subjects' notes: a topic of the specification each, read on My files' page (cudb.c), with drawings (nfig.c).
   docs/NOTES.md: how a note is written, kept and found. The texts are files beside CGOS.g3a, one a subject (CGNBIO.CGP ...), made from
   cgos/notes/ by tools/notes.py; this file and nfig.c are the part CGNOTES.CGP */
#pragma once
#include <stdbool.h>
#include <stdint.h>

bool notes_there(int subject);              /* (core, notesidx.c) the subject has notes on this calculator */
bool notes_run(int subject);                /* its topics in the board's order; true: HOME */
bool notes_open(int subject, int topic, int at);        /* one of them, from byte at of its text on (-1: its start); true: HOME */

/* (core, notesidx.c) A subject's file: its topics, its sections and its search words, read once and kept until notes_close */
typedef struct {
    uint8_t *b;                             /* the index, unpacked */
    int nt, ns;                             /* topics, sections */
    uint32_t board;                         /* the board's bit in this file */
    int nb;                                 /* which of the file's boards that is */
    int subject;
} notes_t;
notes_t *notes_index(int subject);          /* NULL: none, or it can't be read */
void notes_close(void);
typedef struct { char const *ref, *title, *group; uint32_t boards; int first, sections; } ntopic_t;
ntopic_t notes_topic(notes_t const *x, int i);
char *notes_text(notes_t const *x, int i, int *n);      /* its text for the board in use, malloc'd */
typedef struct { int topic, at; char const *head; } nsect_t;
nsect_t notes_section(notes_t const *x, int i);
