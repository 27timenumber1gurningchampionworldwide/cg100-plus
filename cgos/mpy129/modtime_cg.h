/* PY129: time.time() and time.localtime(): the calculator's own clock (System > Date and Time) */
#include "shared/timeutils/timeutils.h"
uint32_t mpy_app_clock(void);           /* seconds since 1 Jan 2000 */
#define SINCE_1970 946684800            /* ... and from 1970 to there */
static void mp_time_localtime_get(timeutils_struct_time_t *tm)
{
    timeutils_seconds_since_epoch_to_struct_time((mp_timestamp_t)mpy_app_clock() + SINCE_1970, tm);
}
/* (with its milliseconds, so that two times a script takes can be told apart) */
uint64_t mpy129_time_ms(void);
/* (seconds that only go up, as in Python 3: NumWorks' scripts ask for it) */
static mp_obj_t time_monotonic(void) { return mp_obj_new_float((mp_float_t)mp_hal_ticks_ms() / 1000); }
static MP_DEFINE_CONST_FUN_OBJ_0(time_monotonic_obj, time_monotonic);
#define MICROPY_PY_TIME_EXTRA_GLOBALS { MP_ROM_QSTR(MP_QSTR_monotonic), MP_ROM_PTR(&time_monotonic_obj) },
static mp_obj_t mp_time_time_get(void) { return mp_obj_new_float((mp_float_t)mpy129_time_ms() / 1000); }
