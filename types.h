#ifndef TYPES_H
#define TYPES_H

#ifdef __cplusplus
extern "C" {
#endif

#define MAX_CHAR 32
#define DAY_IN_SEC 86400.0
#define TIME_DIFF(a, b) ((double)((a) - (b)))

typedef enum {FALSE, TRUE} Bool;

typedef enum {ERR, OK} Status;

/* Moon */
typedef enum {UNKNOWN_PHASE, NEW, CRESCENT, QUARTER, GIBBOUS, FULL} Phases;

typedef enum {UNKNOWN_CYCLE, WAXING, WANING} Cycle;

/* Shower */
typedef enum {UNKNOWN_INTENSITY, NO_SHOWER, MINOR, MODERATE, MAJOR} ShowerIntensity;

typedef enum {MENU_MAIN, MENU_SHOWER, MENU_MOON} MenuState;

#ifdef __cplusplus
}
#endif

#endif