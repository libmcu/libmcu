# SPDX-License-Identifier: MIT

COMPONENT_NAME = esp_idf_ble_gatt_flags

# The mapping is header-only. Put main in the runner's required archive.
SRC_FILES = src/test_all.cpp
TEST_SRC_FILES = src/esp-idf/ble_gatt_flags_test.cpp

INCLUDE_DIRS = \
	../ports/esp-idf \
	../interfaces/ble/include \
	stubs/esp-idf \
	$(CPPUTEST_HOME)/include

include runners/MakefileRunner
