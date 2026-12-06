/*
 * SPDX-FileCopyrightText: 2026 권경환 Kyunghwan Kwon <k@libmcu.org>
 *
 * SPDX-License-Identifier: MIT
 */

#ifndef LIBMCU_STUB_HOST_BLE_GATT_H
#define LIBMCU_STUB_HOST_BLE_GATT_H

/* The characteristic flags of NimBLE in ESP-IDF v5.3 */
#define BLE_GATT_CHR_F_READ				0x0002
#define BLE_GATT_CHR_F_WRITE				0x0008
#define BLE_GATT_CHR_F_NOTIFY				0x0010
#define BLE_GATT_CHR_F_INDICATE				0x0020
#define BLE_GATT_CHR_F_READ_ENC				0x0200
#define BLE_GATT_CHR_F_READ_AUTHEN			0x0400
#define BLE_GATT_CHR_F_READ_AUTHOR			0x0800
#define BLE_GATT_CHR_F_WRITE_ENC			0x1000
#define BLE_GATT_CHR_F_WRITE_AUTHEN			0x2000
#define BLE_GATT_CHR_F_WRITE_AUTHOR			0x4000

#endif /* LIBMCU_STUB_HOST_BLE_GATT_H */
