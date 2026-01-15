// cat > src/main.c <<'EOF'
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>

#define LED0_NODE DT_ALIAS(led0)

#if !DT_NODE_HAS_STATUS(LED0_NODE, okay)
#error "led0 alias not defined"
#endif

static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(LED0_NODE, gpios);

int main(void)
{
    printk("my_app starting on nucleo_h753zi...\n");

    if (!device_is_ready(led.port)) {
        printk("LED device not ready\n");
        return 0;
    }

    if (gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE) < 0) {
        printk("Failed to configure LED\n");
        return 0;
    }

    while (1) {
        gpio_pin_toggle_dt(&led);
        printk("tick\n");
        k_sleep(K_MSEC(500));
    }
}
// EOF