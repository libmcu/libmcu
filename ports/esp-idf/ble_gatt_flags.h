/*
 * SPDX-FileCopyrightText: 2026 권경환 Kyunghwan Kwon <k@libmcu.org>
 *
 * SPDX-License-Identifier: MIT
 */

#ifndef LIBMCU_ESP_IDF_BLE_GATT_FLAGS_H
#define LIBMCU_ESP_IDF_BLE_GATT_FLAGS_H

#include <stdint.h>
#include "host/ble_gatt.h"
#include "libmcu/ble.h"

static inline uint16_t lm_ble_gatt_flags(uint16_t op)
{
	return ((op & BLE_GATT_OP_READ) ? BLE_GATT_CHR_F_READ : 0) |
		((op & BLE_GATT_OP_WRITE) ? BLE_GATT_CHR_F_WRITE : 0) |
		((op & BLE_GATT_OP_NOTIFY) ? BLE_GATT_CHR_F_NOTIFY : 0) |
		((op & BLE_GATT_OP_INDICATE) ? BLE_GATT_CHR_F_INDICATE : 0) |
		((op & BLE_GATT_OP_ENC_READ) ? BLE_GATT_CHR_F_READ_ENC : 0) |
		((op & BLE_GATT_OP_AUTH_READ) ? BLE_GATT_CHR_F_READ_AUTHEN : 0) |
		((op & BLE_GATT_OP_AUTHORIZE_READ) ?
				BLE_GATT_CHR_F_READ_AUTHOR : 0) |
		((op & BLE_GATT_OP_ENC_WRITE) ? BLE_GATT_CHR_F_WRITE_ENC : 0) |
		((op & BLE_GATT_OP_AUTH_WRITE) ?
				BLE_GATT_CHR_F_WRITE_AUTHEN : 0) |
		((op & BLE_GATT_OP_AUTHORIZE_WRITE) ?
				BLE_GATT_CHR_F_WRITE_AUTHOR : 0);
}

#endif /* LIBMCU_ESP_IDF_BLE_GATT_FLAGS_H */
