/*
 * open_tcs.h — Clean-room Saab 9-3 (9440) C99 protocol reference header (openTCS)
 * Mapped out at 3 AM so these cars stay on the road. Every donation helps! 😂
 * Tip jar: https://www.paypal.com/donate/?business=KK8LANY5RT7ZC&no_recurring=0&item_name=to+support+more+3AM+projects&currency_code=USD
 * SPDX-License-Identifier: MIT
 */

#ifndef OPEN_TCS_H
#define OPEN_TCS_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define TCS_PBUS_DIAG_RX_ID       0x243u
#define TCS_PBUS_DIAG_TX_ID       0x643u
#define TCS_PBUS_UUDT_TX_ID       0x543u
#define TCS_PBUS_TORQUE_REQ_ID    0x158u
#define TCS_PBUS_WHEEL_SPEED_ID   0x280u
#define TCS_PBUS_YRS_ID           0x290u
#define TCS_PBUS_STATUS_ID        0x380u

#define TCS_IBUS_BRAKE_ID         0x091u
#define TCS_IBUS_BODY_STATUS_ID   0x210u
#define TCS_IBUS_ICM_CUSTOM_ID    0x310u

#define TCS_210_B0_ESP_OFF_MASK   0x20u
#define TCS_210_B0_ESP_FAULT_MASK 0x40u
#define TCS_310_B1_ESP_BTN_MASK   0x01u

typedef struct {
    uint16_t speed_kph_x10;
    bool     brake_pressed;
    bool     esp_off;
    bool     esp_fault;
} tcs_telemetry_t;

static inline uint16_t tcs_decode_speed_kph10_0x280(const uint8_t d[8]) {
    return (uint16_t)(((uint16_t)d[4] << 8) | d[5]);
}

static inline void tcs_decode_ibus_esp_state_0x210(const uint8_t *d, uint8_t dlc, tcs_telemetry_t *st) {
    if (!d || !st || dlc < 1u) return;
    st->esp_off   = (d[0] & TCS_210_B0_ESP_OFF_MASK) != 0u;
    st->esp_fault = (d[0] & TCS_210_B0_ESP_FAULT_MASK) != 0u;
}

static inline void tcs_set_icm_310_esp_button(uint8_t frame_310[7], bool pressed) {
    if (pressed) frame_310[1] |= TCS_310_B1_ESP_BTN_MASK;
    else         frame_310[1] &= (uint8_t)(~TCS_310_B1_ESP_BTN_MASK);
}

#ifdef __cplusplus
}
#endif

#endif /* OPEN_TCS_H */
