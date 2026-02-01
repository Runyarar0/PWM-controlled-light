#include "watchdog.h"


void watchdog_init(void) {
    IWDG->KR = 0x5555;
    IWDG->PR = 3;
    while(IWDG->SR & IWDG_SR_PVU);
    IWDG->RLR = 1249;
    while(IWDG->SR & IWDG_SR_RVU);
    IWDG->KR = 0xAAAA;
    IWDG->KR = 0xCCCC;
}

//refreshing watchdog timer
void watchdog_refresh(void) {
    IWDG->KR = 0xAAAA;
}
