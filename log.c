#include "log.h"

// UART por la que sale el log (la fija log_init)
static lpc_uart* log_uart = 0;
// nivel máximo de importancia que se imprime
static log_level log_nivel_max = LOG_INFO;

// etiqueta de cada nivel, en el MISMO orden que el enum log_level
static const char* const log_prefijos[] = {
    "[ERROR] ",     // posición 0 = LOG_ERROR
    "[WARNING] ",   // posición 1 = LOG_WARNING
    "[INFO] "       // posición 2 = LOG_INFO
};

void log_init(lpc_uart* uart, log_level nivel_maximo)
{
    log_uart = uart; // guardamos uart en log_uart
    log_nivel_max = nivel_maximo; // guardamos nivel_maximo en log_nivel_max
}

void log_print(log_level nivel, const char* mensaje){
    if(log_uart == 0){
        return;
    }
    else if(nivel > log_nivel_max){
        return;
    }
    uart_print(log_uart, log_prefijos[nivel]);   // 1. la etiqueta, p. ej. "[INFO] "
    uart_print(log_uart, mensaje);               // 2. el mensaje, p. ej. "boton pulsado"
    uart_print(log_uart, "\r\n");                // 3. el salto de línea
}