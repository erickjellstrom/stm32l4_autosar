/* SWC/Swc_Switch.c */

#include "Swc_Switch.h"
#include "Rte_Swc_Switch.h"


#define SWITCH_DEBOUNCE_CNT  3u

static boolean pressed;      /* debounced button state */
static boolean switchState;  /* toggles on each press */
static uint8   cnt;

void Swc_Switch_Init(void)
{
    pressed = FALSE;
    switchState = FALSE;
    cnt = 0u;
}

void Swc_Switch_Run_100ms(void)
{
    boolean raw = FALSE;

    if (Rte_Call_Button_Read(&raw) != E_OK) {
        return;
    }

    if (raw != pressed) {                    /* input differs from stable state */
        if (++cnt >= SWITCH_DEBOUNCE_CNT) {  /* ...for N samples in a row */
            pressed = raw;
            cnt = 0u;
            if (pressed) {                   /* act on the press, not the release */
                switchState = !switchState;
            }
        }
    } else {
        cnt = 0u;                            /* bounce or glitch: start over */
    }
}