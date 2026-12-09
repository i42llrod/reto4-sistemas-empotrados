#include <stdint.h>
#include "lpc2378.h" 
#include "uart.h"
#include "log.h"

volatile uint8_t flags;
const char* uint8_tToString(uint8_t number)
{
    static char sNumber[3];
    if(number >= 100)
    {
        sNumber[0] = (number / 100) + '0';
        number %= 100;
        if(number >= 10)
            sNumber[1] = (number / 10) + '0';
        else
            sNumber[1] = '0'; 
        number %= 10;
        sNumber[2] = number + '0'; 
    }
    else if(number >= 10)
    {
        sNumber[0] = (number / 10) + '0';
        number %= 10;
        sNumber[1] = number + '0';
        sNumber[2] = 0;
    }
    else
    {
        sNumber[0] = number + '0';
        sNumber[1] = 0;
        sNumber[2] = 0;
    }

    return sNumber;
}

void delay_ms(uint32_t ms)
{
    if (ms == 0u)
        return;

    T0TCR = 2u;
    T0TCR = 1u;

    while (T0TC < ms)
    {
        // Espera activa
    }
    T0TCR = 0u;
}

/* Required by startup.S */
void irq_handler_c(void)
{
    if (VICIRQStatus & (1u << 14))
    {
        flags |= (1u << 0);
        T0TC = 0;
        EXTINT = (1u << 0);
    }
    else if(VICIRQStatus & (1u << 4))
    {
        if(T0IR & (1u << 0))
        {
            flags |= (1u << 1);
            T0IR = (1u << 0);
        }   
    }
}

/* Required by startup.S */
void fiq_handler_c(void)
{
    for (;;) {
    }
}

int main(void)
{
    PINSEL4 &= ~(0b1100001111111111111111);
    PINSEL4 |= (1u << 20);


    FIO2DIR0 = 255u;
    FIO2DIR1 &= ~(1 << 2);
    PINMODE4 &= ~(3u << 20);


    lpc_uart myUart1;
    uint8_t err = uart_init(1, 9600, &myUart1);
    if(err == ERR_UART_OK)
    {
        FIO2SET0 = (1u << 0);
    }
    else if (err == ERR_UART_INVALID_UART)
    {
        FIO2SET0 = (1u << 1);
    }
    else if (err == ERR_UART_INVALID_BAUDS)
    {
        FIO2SET0 = (1u << 2);
    }
    else
        FIO2SET0 = (1u << 3);

    log_init(&myUart1, LOG_INFO);   // el log usará la UART1 e imprimirá todos los niveles (ERROR, WARNING e INFO)
    log_print(LOG_INFO, "sistema iniciado");

    EXTMODE |= (1u << 0);
    EXTPOLAR &= ~(1u << 0);
    EXTINT = (1u << 0);
    VICIntSelect &= ~(1u << 14);
    
    PCLKSEL0 &= ~(1u << 3);
    PCLKSEL0 |= (1u << 2);
    T0PR = 3999u;
    T0MR0 = 10000;
    T0MCR = 3u;
    T0IR = 0xFFu;
    VICIntSelect &= ~(1u << 4);

    flags = 0;
    uint8_t counter = 0;
    // habilitamos la interrupción por EINT0
    VICIntEnable |=(1u << 14);
    // habilitamos la interrupción por TIMER0
    VICIntEnable |=(1u << 4);
    T0TCR = 1u;

     while(1)
    {
        PCON |= (1u << 0);                // dormir hasta una interrupción

        if (flags & (1u << 0))            // ¿ha sido el botón? (bit 0)
        {
            counter++;                    // sumamos 1
            FIO2CLR0 = ~counter;          // apagamos los LEDs que son 0
            FIO2SET0 = counter;           // encendemos los LEDs que son 1
            log_print(LOG_INFO, "boton pulsado");
            if (counter == 0)             // ha pasado de 255 a 0
                log_print(LOG_WARNING, "el contador ha desbordado y vuelve a 0");
        }
        if (flags & (1u << 1))            // ¿ha sido el timer? (bit 1)
        {
            log_print(LOG_ERROR, "tiempo expirado: 10 s sin pulsar el boton");
        }
        flags = 0;                        // eventos atendidos
    }
    return 0;
}