/*
Funciones que pueden interesar:

https://algoritmos9511.gitlab.io/_downloads/e1ac04d57c11925f0283040c533417bb/tiempo.pdf

asctime ()- Convertir hora en serie de caracteres
    char *asctime(const struct tm *time);

ctime ()- Convertir hora en serie de caracteres
    char *ctime(const time_t *time);

time ()- Determinar hora actual
    time_t time(time_t *timeptr);

time_t

struct tm
    tiene todo de segudnos min horas dia etc separado

https://www.ibm.com/docs/es/i/7.5.0?topic=functions-localtime-r-convert-time-restartable

*/

/**
 * @file clock.c
 * @author José Miguel Romero Oubiña
 * @brief Funciones para obtener la hora actual y convertirla a hora local
 * @version 0.1
 * @date 2026-07-17
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include <time.h>
#include "clock.h"

/* Obtiene la hora actual en formato time_t */
time_t clock_now() {
    time_t now = time(NULL);
    if(now == ((time_t) - 1)) return (time_t) - 1;

    return now;
}

/* time_t (segundos desde 1970, UTC) -> struct tm, sin depender de la libc */
static void secs_to_tm(time_t t, struct tm *out) {
    long long days = (long long)(t / 86400);
    long rem = (long)(t % 86400);
    long long z, era;
    unsigned doe, yoe, doy, mp, d, m;
    long long y;
    static const int cum[12] = {0,31,59,90,120,151,181,212,243,273,304,334};
    int leap;

    if(rem < 0) { rem += 86400; days--; }

    out->tm_hour = rem / 3600;
    out->tm_min  = (rem % 3600) / 60;
    out->tm_sec  = rem % 60;

    out->tm_wday = (int)((days + 4) % 7);   /* 1970-01-01 fue jueves */
    if(out->tm_wday < 0) out->tm_wday += 7;

    /* algoritmo de días civiles */
    z   = days + 719468;
    era = (z >= 0 ? z : z - 146096) / 146097;
    doe = (unsigned)(z - era * 146097);
    yoe = (doe - doe/1460 + doe/36524 - doe/146096) / 365;
    y   = (long long)yoe + era * 400;
    doy = doe - (365*yoe + yoe/4 - yoe/100);
    mp  = (5*doy + 2) / 153;
    d   = doy - (153*mp + 2)/5 + 1;
    m   = (mp < 10) ? mp + 3 : mp - 9;
    if(m <= 2) y++;

    leap = ((y % 4 == 0) && (y % 100 != 0)) || (y % 400 == 0);

    out->tm_year  = (int)(y - 1900);
    out->tm_mon   = (int)m - 1;
    out->tm_mday  = (int)d;
    out->tm_yday  = cum[m - 1] + (int)d - 1 + ((leap && m > 2) ? 1 : 0);
    out->tm_isdst = 0;
}

/* Convierte una hora en formato time_t a struct tm */
struct tm clock_get_local(time_t now) {
    struct tm resultado;

    secs_to_tm(now, &resultado);
    return resultado;
}

#include <time.h>
#include "clock.h"

/* Obtiene la hora actual en formato time_t */
time_t clock_now(void) {
    time_t now = time(NULL);
    if (now == (time_t)-1) {
        return (time_t)-1;
    }
    return now;
}

/* Convierte una hora en formato time_t a hora local */
struct tm clock_get_local(time_t now) {
    struct tm resultado = {0}; // Inicializa todos los campos a 0 por seguridad

    if (now != (time_t)-1) {
        localtime_r(&now, &resultado);
    }
    
    return resultado;
}



