/**
 ******************************************************************************
 * @file    hvc_charging.h
 * @brief   HVC Charging Control Module Header
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2025 Longhorn Racing Electric
 * All rights reserved.
 *
 ******************************************************************************
 */

#ifndef HVC_CHARGING_H
#define HVC_CHARGING_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Run one charging control iteration (call at 10 Hz from HVC_STATE_CHARGING).
 *
 * Commands a fixed pack voltage ceiling and tapers the current ceiling as the
 * highest cell approaches its voltage limit. Disabling charging requests zero
 * current and an explicit charger stop.
 */
void hvc_control_charging(bool enable);

#ifdef __cplusplus
}
#endif

#endif /* HVC_CHARGING_H */
