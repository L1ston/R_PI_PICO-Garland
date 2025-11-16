#include "pico/stdlib.h"

#define LED1_PIN 15
#define LED2_PIN 8
#define LED3_PIN 4
#define BUTTON_PIN 19
//#define LED4_PIN 16
//#define LED5_PIN 20
//#define LED6_PIN 0

int lightMode = 0;
bool previously_button_state = true;
absolute_time_t  previously_mode_change_time = 0;
absolute_time_t previously_animation_change_time = 0;
int animation_step = 0;

bool button_antidrift(uint pin)
{
    bool current_state = gpio_get(pin);

    if(previously_button_state && !current_state)
    {
        sleep_ms(50);
        if(!gpio_get(pin)) 
        {
            previously_button_state = current_state;
            return true;
        }
    }
    else if (!previously_button_state && current_state)  // Обнаружили отпускание
    {
        previously_button_state = current_state;
    }

    return false;
}

int main() 
{
    gpio_init(BUTTON_PIN);
    gpio_set_dir(BUTTON_PIN, GPIO_IN);
    gpio_pull_up(BUTTON_PIN);

    gpio_init(LED1_PIN);
    gpio_init(LED2_PIN);
    gpio_init(LED3_PIN);
    //gpio_init(LED4_PIN);
    //gpio_init(LED5_PIN);
    //gpio_init(LED6_PIN);

    gpio_set_dir(LED1_PIN, GPIO_OUT);
    gpio_set_dir(LED2_PIN, GPIO_OUT);
    gpio_set_dir(LED3_PIN, GPIO_OUT);
    //gpio_set_dir(LED4_PIN, GPIO_OUT);
    //gpio_set_dir(LED5_PIN, GPIO_OUT);
    //gpio_set_dir(LED6_PIN, GPIO_OUT);

    previously_mode_change_time = get_absolute_time();
    previously_animation_change_time = get_absolute_time();

    while (true) {
        absolute_time_t current_time = get_absolute_time();

        if(button_antidrift(BUTTON_PIN))
        {
            lightMode = (lightMode + 1) % 3;
            animation_step = 0;
            previously_mode_change_time = current_time;
        }

        int64_t time_diff = absolute_time_diff_us(previously_animation_change_time, current_time);

        if(time_diff > 500000) 
        {
            previously_animation_change_time = current_time;

            if(lightMode == 0)
            {
                if(animation_step == 0)
                {
                    gpio_put(LED1_PIN, 1);
                    gpio_put(LED2_PIN, 0);
                    gpio_put(LED3_PIN, 1);
                    //gpio_put(LED4_PIN, 0);
                    //gpio_put(LED5_PIN, 1);
                    //gpio_put(LED6_PIN, 0);
                    animation_step = 1;
                }
                else 
                {
                    gpio_put(LED1_PIN, 0);
                    gpio_put(LED2_PIN, 1);
                    gpio_put(LED3_PIN, 0);
                    //gpio_put(LED4_PIN, 1);
                    //gpio_put(LED5_PIN, 0);
                    //gpio_put(LED6_PIN, 1);
                    animation_step = 0;
                }
            }
            else if(lightMode == 1)
            {
                if(animation_step == 0)
                {
                    gpio_put(LED1_PIN, 1);
                    gpio_put(LED2_PIN, 0);
                    gpio_put(LED3_PIN, 0);
                    //gpio_put(LED4_PIN, 0);
                    //gpio_put(LED5_PIN, 1);
                    //gpio_put(LED6_PIN, 0);
                    animation_step = 1;
                }
                else if(animation_step == 1)
                {
                    gpio_put(LED1_PIN, 0);
                    gpio_put(LED2_PIN, 1);
                    gpio_put(LED3_PIN, 0);
                    //gpio_put(LED4_PIN, 1);
                    //gpio_put(LED5_PIN, 0);
                    //gpio_put(LED6_PIN, 1);
                    animation_step = 2;
                }
                else 
                {
                    gpio_put(LED1_PIN, 0);
                    gpio_put(LED2_PIN, 0);
                    gpio_put(LED3_PIN, 1);
                    //gpio_put(LED4_PIN, 1);
                    //gpio_put(LED5_PIN, 0);
                    //gpio_put(LED6_PIN, 1);
                    animation_step = 0;
                }
            }
            else if(lightMode == 2)
            {
                if(animation_step == 0)
                {
                    gpio_put(LED1_PIN, 1);
                    gpio_put(LED2_PIN, 1);
                    gpio_put(LED3_PIN, 1);
                    animation_step = 1;
                }
                else 
                {
                    gpio_put(LED1_PIN, 0);
                    gpio_put(LED2_PIN, 0);
                    gpio_put(LED3_PIN, 0);
                    animation_step = 0;
                }
            }
        }
        sleep_ms(10);
    }
}