#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/uart.h"
#include "hardware/adc.h"
#include "tusb.h"

// UART defines
// By default the stdout UART is `uart0`, so we will use the second one
#define UART_ID uart1
#define BAUD_RATE 115200

// Use pins 4 and 5 for UART1
// Pins can be changed, see the GPIO function select table in the datasheet for information on GPIO assignments
#define UART_TX_PIN 4
#define UART_RX_PIN 5

//Linear encoder pin
#define LINEAR_PIN 26


int main()
{
    stdio_init_all();

    // Set up our UART
    uart_init(UART_ID, BAUD_RATE);
    // Set the TX and RX pins by using the function select on the GPIO
    // Set datasheet for more information on function select
    gpio_set_function(UART_TX_PIN, GPIO_FUNC_UART);
    gpio_set_function(UART_RX_PIN, GPIO_FUNC_UART);
    
    //set up adc pin
    adc_gpio_init(LINEAR_PIN);
    adc_select_input(0);

    // Use some the various UART functions to send out data
    // In a default system, printf will also output via the default UART
    
    // Send out a string, with CR/LF conversions
    uart_puts(UART_ID, " Hello, UART!\n");
    
    //set up tinyusb device mode
    tusb_rhport_init_t dev_init = {
    .role  = TUSB_ROLE_DEVICE,
    .speed = TUSB_SPEED_HIGH
     };
    tusb_init(0, &dev_init);


    while (true) {
        tud_task();
        printf("Hello, world!\n");
        sleep_ms(1000);
    }
}

void USB0_IRQHandler(void) {
  // forward interrupt port 0 to TinyUSB stack
  tusb_int_handler(0, true);
}

void USB1_IRQHandler(void) {
  // forward interrupt port 1 to TinyUSB stack
  tusb_int_handler(1, true);
}
