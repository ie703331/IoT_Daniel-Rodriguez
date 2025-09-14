#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define LED_BRIGHTNESS "/sys/class/leds/gpio-led/brightness"
#define RANDOM_DEVICE "/dev/urandom"

int main() {
    FILE *led_file, *random_file;
    unsigned char random_byte;
    
    // Open the random device for reading
    random_file = fopen(RANDOM_DEVICE, "rb");
    if (random_file == NULL) {
        perror("Failed to open random device");
        return 1;
    }
    
    // Open LED brightness file for writing
    led_file = fopen(LED_BRIGHTNESS, "w");
    if (led_file == NULL) {
        perror("Failed to open LED brightness file");
        fclose(random_file);
        return 1;
    }
    
    while (1) {
        // Read one byte from random device
        if (fread(&random_byte, sizeof(unsigned char), 1, random_file) != 1) {
            perror("Failed to read from random device");
            break;
        }
        
        // Control LED based on random value
        if (random_byte > 128) {
            fputs("1", led_file);
        } else {
            fputs("0", led_file);
        }
        
        // Flush the output to ensure it's written immediately
        fflush(led_file);
        
        // Wait for one second
        sleep(1);
    }
    
    // Clean up (though we never reach this point in an infinite loop)
    fclose(led_file);
    fclose(random_file);
    
    return 0;
}
