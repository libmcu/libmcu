# SPDX-License-Identifier: MIT

COMPONENT_NAME = esp_idf_spi

SRC_FILES = ../ports/esp-idf/spi.c

TEST_SRC_FILES = \
	src/esp-idf/spi_test.cpp \
	src/test_all.cpp

INCLUDE_DIRS = \
	stubs/esp-idf \
	../interfaces/spi/include \
	../modules/common/include \
	$(CPPUTEST_HOME)/include

include runners/MakefileRunner
