#include "fsm.h"
#include "hw_driver.h"
#include "systick.h"

static void generate_button_events(void)
{
    static ButtonId_TypeDef prev = BUTTON_NONE;
    ButtonId_TypeDef         btn = get_key_value();

    if (prev == BUTTON_REVERSE && btn != BUTTON_REVERSE) {
        fsm_process_event(FSM_EVT_REVERSE_STOP);
    } else if (btn == BUTTON_POWER && prev == BUTTON_NONE) {
        fsm_process_event(FSM_EVT_POWER_BTN);
    } else if (btn == BUTTON_REVERSE && prev == BUTTON_NONE) {
        fsm_process_event(FSM_EVT_REVERSE_START);
    }

    prev = btn;
}

void main(void)
{
    gpio_config();
    adc_init_all();
    systick_init();
    enableInterrupts();

#ifdef DEBUG
    uart1_config();
#endif

    fsm_init();

    while (1) {
        fsm_tick();
        generate_button_events();
    }
}

#ifdef USE_FULL_ASSERT
void assert_failed(uint8_t *file, uint32_t line)
{
    while (1) {}
}
#endif
