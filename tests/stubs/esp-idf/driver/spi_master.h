/* The part of the ESP-IDF SPI master driver that ports/esp-idf/spi.c uses */
#ifndef STUB_SPI_MASTER_H
#define STUB_SPI_MASTER_H

#if defined(__cplusplus)
extern "C" {
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef int esp_err_t;
typedef struct spi_device *spi_device_handle_t;
typedef enum { SPI1_HOST, SPI2_HOST, SPI3_HOST } spi_host_device_t;

#define ESP_OK				0
#define SPI_DMA_CH_AUTO			3
#define SPICOMMON_BUSFLAG_MASTER	1

enum {
	SPI_MASTER_FREQ_8M = 8000000,
	SPI_MASTER_FREQ_9M = 8888888,
	SPI_MASTER_FREQ_10M = 10000000,
	SPI_MASTER_FREQ_11M = 11428571,
	SPI_MASTER_FREQ_13M = 13333333,
	SPI_MASTER_FREQ_16M = 16000000,
	SPI_MASTER_FREQ_20M = 20000000,
	SPI_MASTER_FREQ_26M = 26666666,
	SPI_MASTER_FREQ_40M = 40000000,
	SPI_MASTER_FREQ_80M = 80000000,
};

typedef struct {
	int mosi_io_num;
	int miso_io_num;
	int sclk_io_num;
	int quadwp_io_num;
	int quadhd_io_num;
	uint32_t flags;
} spi_bus_config_t;

typedef struct {
	uint8_t mode;
	int clock_speed_hz;
	int spics_io_num;
	int queue_size;
} spi_device_interface_config_t;

typedef struct {
	size_t length;
	void *user;
	const void *tx_buffer;
	void *rx_buffer;
} spi_transaction_t;

esp_err_t spi_bus_initialize(spi_host_device_t host,
		const spi_bus_config_t *config, int dma);
esp_err_t spi_bus_free(spi_host_device_t host);
esp_err_t spi_bus_add_device(spi_host_device_t host,
		const spi_device_interface_config_t *config,
		spi_device_handle_t *handle);
esp_err_t spi_bus_remove_device(spi_device_handle_t handle);
esp_err_t spi_device_polling_transmit(spi_device_handle_t handle,
		spi_transaction_t *transaction);
esp_err_t spi_device_transmit(spi_device_handle_t handle,
		spi_transaction_t *transaction);

#if defined(__cplusplus)
}
#endif

#endif /* STUB_SPI_MASTER_H */
