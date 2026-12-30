#include "app.h"
#include "hal_gpio.h"
#include "hal_spi.h"
#include "hal_timer.h"


static void hal_init(void)
{
    hal_gpio_init();
    hal_spi_init();
    hal_timer_init();
}

int main(void)
{
    hal_init();
    app_init();

    for (;;)
    {
        app_update();
    }

    return 0;
}
