/*
 * SPDX-License-Identifier: MIT
 */

#include "CppUTest/TestHarness.h"

#include <errno.h>

#include "driver/spi_master.h"
#include "libmcu/spi.h"

struct spi_device {
	int pin_cs;
};

static struct {
	struct spi_device handles[16];
	int nr_handles;
	int nr_bus;
	int last_cs;
	bool bus_in_use; /* by a device registered by others */
} fake;

esp_err_t spi_bus_initialize(spi_host_device_t, const spi_bus_config_t *, int) {
	if (fake.nr_bus) {
		return -1;
	}
	fake.nr_bus++;
	return ESP_OK;
}
esp_err_t spi_bus_free(spi_host_device_t) {
	if (fake.bus_in_use) {
		return -1;
	}
	fake.nr_bus--;
	return ESP_OK;
}
esp_err_t spi_bus_add_device(spi_host_device_t,
		const spi_device_interface_config_t *config,
		spi_device_handle_t *handle) {
	fake.handles[fake.nr_handles].pin_cs = config->spics_io_num;
	*handle = &fake.handles[fake.nr_handles++];
	return ESP_OK;
}
esp_err_t spi_bus_remove_device(spi_device_handle_t) {
	return ESP_OK;
}
esp_err_t spi_device_polling_transmit(spi_device_handle_t handle,
		spi_transaction_t *) {
	if (!handle) {
		return -1;
	}
	fake.last_cs = handle->pin_cs;
	return ESP_OK;
}
esp_err_t spi_device_transmit(spi_device_handle_t handle,
		spi_transaction_t *transaction) {
	return spi_device_polling_transmit(handle, transaction);
}

TEST_GROUP(EspIdfSpi) {
	struct lm_spi *spi;
	struct lm_spi_device *devs[4];
	int nr_devs;

	void setup(void) {
		const struct lm_spi_pin pin = { 1, 2, 3 };
		fake.nr_handles = fake.nr_bus = nr_devs = 0;
		fake.bus_in_use = false;
		fake.last_cs = -1;
		spi = lm_spi_create(2, &pin);
	}
	void teardown(void) {
		fake.bus_in_use = false;
		for (int i = 0; i < nr_devs; i++) {
			lm_spi_delete_device(devs[i]);
		}
		LONGS_EQUAL(0, fake.nr_bus);
	}
	struct lm_spi_device *create_untracked(int pin_cs) {
		return lm_spi_create_device(spi, LM_SPI_MODE_0, 10000000,
				pin_cs);
	}
	struct lm_spi_device *create(int pin_cs) {
		return devs[nr_devs++] = create_untracked(pin_cs);
	}
};

TEST(EspIdfSpi, ShouldKeepDevicesApart_WhenCreatedBeforeEnabled) {
	struct lm_spi_device *a = create(10);
	struct lm_spi_device *b = create(20);
	const uint8_t data = 0;

	CHECK(a != b);
	LONGS_EQUAL(0, lm_spi_enable(a));
	LONGS_EQUAL(-EIO, lm_spi_write(b, &data, 1)); /* not enabled yet */
	LONGS_EQUAL(0, lm_spi_enable(b));
	LONGS_EQUAL(1, fake.nr_bus);

	LONGS_EQUAL(1, lm_spi_write(a, &data, 1));
	LONGS_EQUAL(10, fake.last_cs);
	LONGS_EQUAL(1, lm_spi_write(b, &data, 1));
	LONGS_EQUAL(20, fake.last_cs);
}

TEST(EspIdfSpi, ShouldReuseDevice_WhenDeletedWithoutBeingEnabled) {
	for (int i = 0; i < 20; i++) {
		struct lm_spi_device *dev = create_untracked(i);
		CHECK(dev != NULL);
		LONGS_EQUAL(0, lm_spi_delete_device(dev));
	}
}

TEST(EspIdfSpi, ShouldFreeBus_WhenLastDeviceDeleted) {
	struct lm_spi_device *a = create_untracked(10);
	struct lm_spi_device *b = create_untracked(20);

	lm_spi_enable(a);
	lm_spi_enable(b);

	LONGS_EQUAL(0, lm_spi_delete_device(a));
	LONGS_EQUAL(1, fake.nr_bus);
	LONGS_EQUAL(0, lm_spi_delete_device(b));
	LONGS_EQUAL(0, fake.nr_bus);
}

TEST(EspIdfSpi, ShouldBeEnabledAgain_WhenDisabled) {
	struct lm_spi_device *dev = create(10);
	const uint8_t data = 0;

	LONGS_EQUAL(0, lm_spi_enable(dev));
	LONGS_EQUAL(0, lm_spi_disable(dev));
	LONGS_EQUAL(0, fake.nr_bus);
	LONGS_EQUAL(-EALREADY, lm_spi_disable(dev));

	LONGS_EQUAL(0, lm_spi_enable(dev));
	LONGS_EQUAL(1, fake.nr_bus);
	LONGS_EQUAL(1, lm_spi_write(dev, &data, 1));
}

TEST(EspIdfSpi, ShouldBeEnabledAgain_WhenBusIsStillUsedByOthers) {
	struct lm_spi_device *dev = create(10);

	LONGS_EQUAL(0, lm_spi_enable(dev));
	fake.bus_in_use = true;
	LONGS_EQUAL(0, lm_spi_disable(dev));
	LONGS_EQUAL(1, fake.nr_bus);

	LONGS_EQUAL(0, lm_spi_enable(dev));
	LONGS_EQUAL(1, fake.nr_bus);
}
