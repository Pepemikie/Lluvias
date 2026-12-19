/**
 * @file shower.h
 * @author José Miguel Romero Oubiña
 * @brief Funciones para obtener la información de las lluvias de estrellas
 * @version 0.1
 * @date 2026-07-10
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef SHOWER_H
#define SHOWER_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>
#include <time.h>

#include "types.h"

/** @brief Estructura para representar una lluvia de estrellas */
typedef struct _Shower Shower;

/**
 * @brief Crea una nueva instancia de lluvia de estrellas
 * 
 * @return Puntero a la estructura Shower
 */
Shower* shower_create();

/**
 * @brief Destruye una instancia de lluvia de estrellas
 * 
 * @param shower puntero a la estructura Shower
 */
void shower_destroy(Shower *shower);

/**
 * @brief Carga los datos de las lluvias en el array
 * 
 * @param shower puntero a la estructura Shower
 * @return OK si sale bien, ERR si algo sale mal 
 */
Status shower_load(Shower *shower);

/**
 * @brief Actualiza la información de la próxima lluvia
 * 
 * @param shower puntero a la estructura Shower 
 * @param now estructura tm, de la libreria time
 * @return OK si sale bien, ERR si algo sale mal 
 */
Status shower_update(Shower *shower, struct tm now);

/**
 * @brief Actualiza la visibilidad de la lluvia según la fase lunar
 * 
 * @param shower puntero a la estructura Shower
 * @param moon_phase la fase lunar
 * @return OK si sale bien, ERR si algo sale mal  
 */
Status shower_update_visibility(Shower *shower, Phases moon_phase);

/**
 * @brief Obtiene la fecha y hora del próximo evento de lluvia de estrellas
 * 
 * @param shower puntero a la estructura Shower
 * @return time_t con la fecha y hora del próximo evento, o (time_t)-1 si hay un error 
 */
time_t shower_get_event_time(Shower *shower);

Status shower_next(Shower *shower, struct tm now);

Status shower_prev(Shower *shower, struct tm now);

/**
 * @brief Obtiene el nombre de la lluvia
 * 
 * @param shower puntero a la estructura Shower 
 * @return El nombre de la lluvia
 */
char* shower_get_name(Shower *shower);

/**
 * @brief Obtiene la intensidad de la lluvia
 * 
 * @param shower puntero a la estructura Shower 
 * @return La intensidad de la lluvia
 */
ShowerIntensity shower_get_intensity(Shower *shower);

/**
 * @brief Obtiene si la lluvia es visible
 * 
 * @param shower puntero a la estructura Shower 
 * @return FALSE si no es visible, TRUE si es visible 
 */
Bool shower_get_visible(Shower *shower);

/**
 * @brief Obtiene la hora del pico de la lluvia
 * 
 * @param shower puntero a la estructura Shower 
 * @return La hora pico de la lluvia 
 */
int shower_get_peak_hour(Shower *shower);

/**
 * @brief Obtiene los días restantes hasta la próxima lluvia
 * 
 * @param shower puntero a la estructura Shower 
 * @return Los días restantes hasta la próxima lluvia 
 */
int shower_get_days_until(Shower *shower);

/**
 * @brief Obtiene el número de lluvias cargadas
 * 
 * @param shower puntero a la estructura Shower 
 * @return El número de lluvias cargadas 
 */
int shower_get_num_showers(Shower *shower);

int shower_get_next_index(Shower *shower);

#ifdef DEBUG
/** @brief Imprime la información de la lluvia
 * 
 * @param shower puntero a la estructura Shower 
 */
void shower_print(Shower *shower);
#endif

#ifdef __cplusplus
}
#endif

#endif /* SHOWER_H */