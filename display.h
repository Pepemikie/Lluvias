#ifndef DISPLAY_H
#define DISPLAY_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "types.h"
#include "shower.h"
#include "moon.h"

Status display_get_shower_line1(Shower *shower, char *line1); /* "Perseidas" */

Status display_get_shower_line2(Shower *shower, char *line2); /* "30 dias 03:00h" */

Status display_get_moon_line1(Moon *moon, char *line1); /* "Luna Creciente" */

Status display_get_moon_line2(Moon *moon, char *line2); /* "15d full 10d new" */

#ifdef __cplusplus
}
#endif

#endif /* DISPLAY_H */