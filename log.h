#ifndef _LOG_H_
#define _LOG_H_

#include <stdint.h>      // 1. los tipos (uint8_t, uint32_t…)
#include "lpc2378.h"     // 2. los registros (usa stdint)
#include "uart.h"        // 3. la UART (usa los dos anteriores)

typedef enum { // lo hacemos con un enum porque en el micro pesa mucho menos y es mas facil de manejar
    LOG_ERROR = 0,
    LOG_WARNING,     // vale 1
    LOG_INFO         // vale 2
} log_level;

// Inicializa el log: guarda la UART por la que se enviarán los mensajes
// y el nivel máximo de importancia que se imprimirá. Los mensajes menos
// importantes que ese nivel se ignoran.
void log_init(lpc_uart* uart, log_level nivel_maximo);

// Imprime un mensaje por la UART con su etiqueta de nivel, por ejemplo:
// "[INFO] boton pulsado". Si el nivel es menos importante que el
// nivel máximo fijado en log_init(), el mensaje no se imprime.
void log_print(log_level nivel, const char* mensaje);

#endif