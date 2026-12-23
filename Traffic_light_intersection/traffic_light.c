/*
 * PIC24 Timer1 intersection lab
 * File:   traffic_light.c
 * Author: Emmanuel Aboah Boateng
 * Created on October 12, 2018, 9:59 PM
 */

#include <p24FJ64GB002.h>

_CONFIG1(JTAGEN_OFF & GCP_OFF & GWRP_OFF & ICS_PGx1 & FWDTEN_OFF & WINDIS_OFF & FWPSA_PR32 & WDTPS_PS8192)
_CONFIG3(WPFP_WPFP0 & SOSCSEL_IO & WUTSEL_FST & WPDIS_WPDIS & WPCFG_WPCFGDIS & WPEND_WPENDMEM)
_CONFIG2(IESO_OFF & FNOSC_FRCPLL & OSCIOFNC_OFF & POSCMOD_NONE & PLL96MHZ_ON & PLLDIV_DIV2 & FCKSM_CSECME & IOL1WAY_OFF)
_CONFIG4(DSWDTPS_DSWDTPS3 & DSWDTOSC_LPRC & RTCOSC_LPRC & DSBOREN_OFF & DSWDTEN_OFF)

#include "xc.h"
#include "schedule.h"

int main(void) {
    Schedule schedule = {0};
    TRISB = 0x000;
    T1CON = 0x8030;

    while (1) {
        const Phase output = next_phase(&schedule);
        LATB = output.mask;
        TMR1 = 0;
        while (TMR1 < output.ticks) {
            /* Poll Timer1 until the current phase ends. */
        }
    }
}
