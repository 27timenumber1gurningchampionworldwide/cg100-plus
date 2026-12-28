/* V210SIGNS: the letters of code in a note, all RF_STEP wide (readtext.h). A pack of CGFONT.CGP */
#include "rfont.h"
#include "readfont_code.h"
#define RF_NAME rfont_c
#define RF_STEP RT_CODE_W
#define rf_bold rf_regular              /* (one weight) */
#define rf_bold_px rf_regular_px
#include "readtext.h"
#include "math2d.h"
#include "rfont_draw.h"
