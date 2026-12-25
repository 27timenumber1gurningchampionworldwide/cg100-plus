/* V210CAS: the CAS app (cw_app.c, the part CGCAS.CGP), for HOME and its search */
#ifndef CASAPP_H
#define CASAPP_H
#include <stdbool.h>
#include "subject.h"
#include "settings.h"

/* the number it has where the subjects have theirs (os_cur_subject, the app to open again after an off): behind all there can be */
#define CAS_PLACE NSJ_MAX
bool cas_app_run(void);         /* the part's: true: HOME was pressed */
/* home.c */
bool cas_app_open(void) __attribute__((weak));      /* the app over HOME or its search: true: HOME was pressed (weak: tests link src/ without home.c) */
void cas_app_here(bool on) __attribute__((weak));   /* what asks which app is open is told */
#endif
