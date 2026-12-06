/*
 * SPDX-FileCopyrightText: 2026 권경환 Kyunghwan Kwon <k@libmcu.org>
 *
 * SPDX-License-Identifier: MIT
 */

#include "CppUTest/TestHarness.h"
#include "ble_gatt_flags.h"

TEST_GROUP(BleGattFlags) {
};

TEST(BleGattFlags, ShouldRequireWriteAuthentication_WhenAuthWriteIsAsked) {
	LONGS_EQUAL(BLE_GATT_CHR_F_WRITE_AUTHEN,
			lm_ble_gatt_flags(BLE_GATT_OP_AUTH_WRITE));
}

TEST(BleGattFlags, ShouldRequireWriteAuthorization_WhenAuthorizeWriteIsAsked) {
	LONGS_EQUAL(BLE_GATT_CHR_F_WRITE_AUTHOR,
			lm_ble_gatt_flags(BLE_GATT_OP_AUTHORIZE_WRITE));
}

TEST(BleGattFlags, ShouldMapEachOperationToItsOwnFlag) {
	LONGS_EQUAL(BLE_GATT_CHR_F_READ, lm_ble_gatt_flags(BLE_GATT_OP_READ));
	LONGS_EQUAL(BLE_GATT_CHR_F_WRITE, lm_ble_gatt_flags(BLE_GATT_OP_WRITE));
	LONGS_EQUAL(BLE_GATT_CHR_F_NOTIFY, lm_ble_gatt_flags(BLE_GATT_OP_NOTIFY));
	LONGS_EQUAL(BLE_GATT_CHR_F_INDICATE,
			lm_ble_gatt_flags(BLE_GATT_OP_INDICATE));
	LONGS_EQUAL(BLE_GATT_CHR_F_READ_ENC,
			lm_ble_gatt_flags(BLE_GATT_OP_ENC_READ));
	LONGS_EQUAL(BLE_GATT_CHR_F_READ_AUTHEN,
			lm_ble_gatt_flags(BLE_GATT_OP_AUTH_READ));
	LONGS_EQUAL(BLE_GATT_CHR_F_READ_AUTHOR,
			lm_ble_gatt_flags(BLE_GATT_OP_AUTHORIZE_READ));
	LONGS_EQUAL(BLE_GATT_CHR_F_WRITE_ENC,
			lm_ble_gatt_flags(BLE_GATT_OP_ENC_WRITE));
}

TEST(BleGattFlags, ShouldCombineFlags_WhenOperationsAreCombined) {
	LONGS_EQUAL(BLE_GATT_CHR_F_WRITE | BLE_GATT_CHR_F_WRITE_ENC |
			BLE_GATT_CHR_F_WRITE_AUTHEN,
			lm_ble_gatt_flags(BLE_GATT_OP_WRITE |
				BLE_GATT_OP_ENC_WRITE | BLE_GATT_OP_AUTH_WRITE));
}

TEST(BleGattFlags, ShouldReturnNoFlag_WhenNoOperationIsAsked) {
	LONGS_EQUAL(0, lm_ble_gatt_flags(0));
}
