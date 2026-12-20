#include <LiquidCrystal.h>
//#include <Arduino_RouterBridge.h>

extern "C" {
    #include "types.h"
    #include "moon.h"
    #include "shower.h"
    #include "clock.h"
    #include "display.h"
}

/* ---- LCD y pines ---- */
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

#define BTN1 6
#define BTN2 7
#define BTN3 8

/* ---- Estado del menú ---- */
MenuState state = MENU_MAIN;

/* ---- Módulos ---- */
Shower *shower = NULL;
Moon *moon = NULL;
Moon *moon_now = NULL;

/* ---- Variables de control ---- */
char line1[MAX_CHAR] = "\0";
char line2[MAX_CHAR] = "\0";
time_t now;
struct tm local_time;

/* ---- Debounce ---- */
// Los pulsadores tienen ruido al pulsarle, puede malinterpretarse. Se deja tiempo para que se pulse y no se malinterprete
unsigned long last_press = 0;
#define DEBOUNCE_MS 200

bool button_pressed(int pin) {
    if(digitalRead(pin) == LOW) { // pull_up
        if(millis() - last_press > DEBOUNCE_MS) {
            last_press = millis();
            return true;
        }
    }
    return false;
}

/* ---- Mostrar en LCD ---- */
void lcd_show(const char *l1, const char *l2) {
    if (l1 == NULL || l2 == NULL) {
        return;
    }
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(l1);
    lcd.setCursor(0, 1);
    lcd.print(l2);
}

/* ---- Mostrar menú principal ---- */
void show_main_menu() {
    lcd_show("1.Shower 2.Moon", "3.Exit");
}

/* ---- Calcular y mostrar shower actual ---- */
void show_shower() {
    display_get_shower_line1(shower, line1);
    display_get_shower_line2(shower, line2);
    lcd_show(line1, line2);
}

/* ---- Calcular y mostrar moon ---- */
void show_moon() {
    display_get_moon_line1(moon_now, line1);
    display_get_moon_line2(moon_now, line2);
    lcd_show(line1, line2);
}

/* ---- Mostrar fecha y hora en el LCD ---- */
void show_datetime(time_t t) {
    struct tm d = clock_get_local(t);

    snprintf(line1, MAX_CHAR, "%02d/%02d/%04d", d.tm_mday, d.tm_mon + 1, d.tm_year + 1900);
    snprintf(line2, MAX_CHAR, "%02d:%02d:%02d", d.tm_hour, d.tm_min, d.tm_sec);
    lcd_show(line1, line2);
}

/* ---- Bucle de visibilidad shower ---- */
// Busca la próxima lluvia visible teniendo en cuenta la luna
void find_visible_shower() {
    time_t fecha_evento;

    shower_update(shower, local_time);
    do {
        fecha_evento = shower_get_event_time(shower);
        moon_update(moon, fecha_evento);
        shower_update_visibility(shower, moon_get_phase(moon));
        if(shower_get_visible(shower) == FALSE) {
            if(shower_next(shower, local_time) == ERR) {
                break;
            }
        }
    } while(shower_get_visible(shower) == FALSE);
}

/* ---- FUNCIÓN PUENTE PARA LINUX ---- */ /* De momento en esta versión no hace falta, se carga mediante array, luego se comunicara con el qualcom */
Status puente_cargar_datos() {
    if (shower == NULL) {
        return ERR; // Error: El módulo shower no se ha inicializado en memoria
    }
    
    // Llamamos a la función original pasándole la variable global 'shower'
    if (shower_load(shower) == ERR) {
        lcd_show("ERR: Lecture", "shower.dat");
        return ERR; // Error al leer el fichero
    }
    
    // Si todo ha ido bien, refrescamos el menú y devolvemos 1 (Éxito)
    show_main_menu();
    return OK; 
}

/* ---- setup ---- */
void setup() {
    // Inicializar LCD
    lcd.begin(16, 2);
    lcd.clear();

    // Inicializar botones con pull_up, o sea, esta en HIGH y baja a LOW cuando le pulsas, asi es mas seguro
    pinMode(BTN1, INPUT_PULLUP);
    pinMode(BTN2, INPUT_PULLUP);
    pinMode(BTN3, INPUT_PULLUP);

    // Crear módulos
    moon = moon_create();
    if (moon == NULL) {
        lcd_show("ERR: Memory", "Init Moon");
        while(1); // para el programa si hay error de memoria
    }
    moon_now = moon_create();
    if (moon_now == NULL) {
        moon_destroy(moon);
        lcd_show("ERR: Memory", "Init Moon_now");
        while(1); // para el programa si hay error de memoria
    }
    shower = shower_create();
    if (shower == NULL) {
        moon_destroy(moon);
        moon_destroy(moon_now);
        lcd_show("ERR: Memory", "Init Shower");
        while(1); // para el programa si hay error de memoria
    }

    //Bridge.begin(); //comunicar Qualcom con Microcontrolador

    // Cargar fichero de lluvias
    //Bridge.provide("Cargando Datos", puente_cargar_datos);
    /* Mientras no tenga conexion, se ha de sacar la info a traves de solo llamar a shower_load */
    if(shower_load(shower) == ERR) {
        moon_destroy(moon);
        moon_destroy(moon_now);
        shower_destroy(shower);
        lcd_show("ERR: Lecture", "shower.dat");
        while(1);
    }

    // Obtener hora actual
    /*now = clock_now();
    if (now == (time_t)-1) {
        moon_destroy(moon);
        moon_destroy(moon_now);
        shower_destroy(shower);
        lcd_show("ERR: Time", "Now");
        while(1);
    }
    local_time = clock_get_local(now);*/ /* hace falta modificar esta fncion, da fallos al no conectarse con el procesador*/
    /* no hace falta hacer control de errores porq ya se hace en "now" */
    /* Prueba 1, fecha fija */
    struct tm fecha_prueba = {0};
    fecha_prueba.tm_year = 2026 - 1900;  // 2026
    fecha_prueba.tm_mon  = 12 - 1;        // julio
    fecha_prueba.tm_mday = 21;           // día 29
    fecha_prueba.tm_hour = 12;
    fecha_prueba.tm_isdst = -1;

    now = mktime(&fecha_prueba);
    local_time = clock_get_local(now);

    // Calcular luna de hoy
    if (moon_update(moon_now, now) == ERR) {
        moon_destroy(moon);
        moon_destroy(moon_now);
        shower_destroy(shower);
        lcd_show("ERR: Calc", "Moon_update");
        while(1);
    }

    // Mostrar fecha y hora 3 segundos (o hasta pulsar un botón)
    show_datetime(now);
    unsigned long start = millis();
    while(millis() - start < 3000) {
        if(button_pressed(BTN1) || button_pressed(BTN2) || button_pressed(BTN3)) {
            break;
        }
    }

    // Mostrar menú principal
    show_main_menu();
}

/* ---- loop ---- */
void loop() {
    switch(state) {

        case MENU_MAIN:
            // BTN1 -> entrar en menú shower
            if(button_pressed(BTN1) == true) {
                find_visible_shower();
                show_shower();
                state = MENU_SHOWER;
            }
            // BTN2 -> entrar en menú moon
            else if(button_pressed(BTN2) == true) {
                show_moon();
                state = MENU_MOON;
            }
            // BTN3 -> salir (libera memoria y termina)
            else if(button_pressed(BTN3) == true) {
                moon_destroy(moon);
                moon_destroy(moon_now);
                shower_destroy(shower);
                lcd_show("Bye Bye!", "");
                while(1);
            }
            break;

        case MENU_SHOWER:
            // BTN1 -> lluvia anterior visible
            if(button_pressed(BTN1) == true) {
                if(shower_prev(shower, local_time) != ERR) {
                    time_t fecha = shower_get_event_time(shower);
                    moon_update(moon, fecha);
                    shower_update_visibility(shower, moon_get_phase(moon));
                }
                show_shower();
            }
            // BTN2 -> lluvia siguiente visible
            else if(button_pressed(BTN2) == true) {
                if(shower_next(shower, local_time) != ERR) {
                    time_t fecha = shower_get_event_time(shower);
                    moon_update(moon, fecha);
                    shower_update_visibility(shower, moon_get_phase(moon));
                }
                show_shower();
            }
            // BTN3 -> volver al menú principal
            else if(button_pressed(BTN3) == true) {
                state = MENU_MAIN;
                show_main_menu();
            }
            break;

        case MENU_MOON:
            if(button_pressed(BTN3) == true) {
                state = MENU_MAIN;
                show_main_menu();
            }
            break;
            /*
            // BTN1 -> días hasta luna nueva
            if(button_pressed(BTN1) == true) {
                snprintf(line1, MAX_CHAR, "New Moon");
                snprintf(line2, MAX_CHAR, "in %d days", moon_get_days_until_new(moon_now));
                lcd_show(line1, line2);
            }
            // BTN2 -> días hasta luna llena
            else if(button_pressed(BTN2) == true) {
                snprintf(line1, MAX_CHAR, "Full Moon");
                snprintf(line2, MAX_CHAR, "in %d days", moon_get_days_until_full(moon_now));
                lcd_show(line1, line2);
            }
            // BTN3 -> volver al menú principal
            else if(button_pressed(BTN3) == true) {
                state = MENU_MAIN;
                show_main_menu();
            }
            break;*/
    }
}
