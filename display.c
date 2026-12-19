#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "types.h"
#include "display.h"

Status display_get_shower_line1(Shower *shower, char *line1) { /* Perseidas */
    if(!shower || !line1) return ERR;

    line1[0] = '\0';

    snprintf(line1, MAX_CHAR, "%s", shower_get_name(shower));

    return OK;
}

Status display_get_shower_line2(Shower *shower, char *line2){ /* "30 dias 03:00h" */
    if(!shower || !line2) return ERR;

    line2[0] = '\0';

    if(shower_get_peak_hour(shower) > 9)
        snprintf(line2, MAX_CHAR, "%ddays %d:00h", shower_get_days_until(shower), shower_get_peak_hour(shower));
    else
        snprintf(line2, MAX_CHAR, "%ddays 0%d:00h", shower_get_days_until(shower), shower_get_peak_hour(shower));

    return OK;
}

/* typedef enum {UNKNOWN_PHASE, NEW, CRESCENT, QUARTER, GIBBOUS, FULL} Phases;*/
Status display_get_moon_line1(Moon *moon, char *line1) { /* "Luna Creciente" */
    if(!moon || !line1) return ERR;

    line1[0] = '\0';

    if(moon_get_cycle(moon) == WANING) {
        if(moon_get_phase(moon) == CRESCENT) {
            snprintf(line1, MAX_CHAR, "WANING CRESCENT");
        }
        else if(moon_get_phase(moon) == QUARTER) {
            snprintf(line1, MAX_CHAR, "WANING QUARTER");
        }
        else if(moon_get_phase(moon) == GIBBOUS) {
            snprintf(line1, MAX_CHAR, "WANING GIBBOUS");
        }
    }

    else if(moon_get_cycle(moon) == WAXING) {
        if(moon_get_phase(moon) == CRESCENT) {
            snprintf(line1, MAX_CHAR, "WAXING CRESCENT");
        }
        else if(moon_get_phase(moon) == QUARTER) {
            snprintf(line1, MAX_CHAR, "WAXING QUARTER");
        }
        else if(moon_get_phase(moon) == GIBBOUS) {
            snprintf(line1, MAX_CHAR, "WAXING GIBBOUS");
        }
    }

    if(moon_get_phase(moon) == NEW) {
        snprintf(line1, MAX_CHAR, "NEW");
    }
    else if(moon_get_phase(moon) == FULL) {
        snprintf(line1, MAX_CHAR, "FULL");
    }

    return OK;
}

Status display_get_moon_line2(Moon *moon, char *line2) {/* "15d full 10d new" */
    if(!moon || !line2) return ERR;

    line2[0] = '\0';

    snprintf(line2, MAX_CHAR, "%dd FULL %dd NEW", moon_get_days_until_full(moon), moon_get_days_until_new(moon));

    return OK;
}