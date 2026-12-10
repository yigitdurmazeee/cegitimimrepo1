#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/spi_slave.h"
#include "driver/gpio.h"

#define PIN_SCLK   18
#define PIN_MOSI   23
#define PIN_MISO   19
#define PIN_CS     5
#define RCV_HOST   SPI3_HOST

#define BUF_SIZE   64
#define ACK        0xA5
#define NACK       0x5A

void app_main(void)
{
    spi_bus_config_t buscfg = {
        .mosi_io_num   = PIN_MOSI,
        .miso_io_num   = PIN_MISO,
        .sclk_io_num   = PIN_SCLK,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
    };

    spi_slave_interface_config_t slvcfg = {
        .mode         = 0,
        .spics_io_num = PIN_CS,
        .queue_size   = 1,
        .flags        = 0,
    };

    gpio_set_pull_mode(PIN_CS, GPIO_PULLUP_ONLY);
    ESP_ERROR_CHECK(spi_slave_initialize(RCV_HOST, &buscfg, &slvcfg, SPI_DMA_DISABLED));

    uint8_t rx[BUF_SIZE];
    uint8_t tx_bos[BUF_SIZE] = {0};
    uint8_t cevap_tx[4];
    uint8_t cevap_rx[4];
    spi_slave_transaction_t t;

    printf("ESP32 SPI slave hazir (ACK/NACK)...\n");

    while (1)
    {
        /* ---------- 1. Paketi al ---------- */
        memset(rx, 0, sizeof(rx));
        memset(&t, 0, sizeof(t));
        t.length    = BUF_SIZE * 8;
        t.rx_buffer = rx;
        t.tx_buffer = tx_bos;
        ESP_ERROR_CHECK(spi_slave_transmit(RCV_HOST, &t, portMAX_DELAY));

        int alinan = t.trans_len / 8;

        /* ---------- 2. Kontrol et ---------- */
        uint8_t sonuc = NACK;
        uint8_t len   = 0;

        if (alinan >= 2)
        {
            len = rx[0];
            if (len + 2 == alinan)                       // uzunluk + veri + checksum
            {
                uint8_t cs = len;
                for (int i = 0; i < len; i++)
                    cs += rx[1 + i];

                if (cs == rx[1 + len])
                    sonuc = ACK;
            }
        }

        /* ---------- 3. Cevabı gönder (master'ın 2. transferinde) ---------- */
        memset(&t, 0, sizeof(t));
        cevap_tx[0] = sonuc;
        t.length    = 8;
        t.tx_buffer = cevap_tx;
        t.rx_buffer = cevap_rx;
        ESP_ERROR_CHECK(spi_slave_transmit(RCV_HOST, &t, portMAX_DELAY));

        /* ---------- 4. Ekrana yaz (cevaptan SONRA, zaman kaybetmemek için) ---------- */
        if (sonuc == ACK)
        {
            printf("ACK  -> %.*s\n", len, (char*)&rx[1]);
        }
        else
        {
            printf("NACK -> %d bayt: ", alinan);
            for (int i = 0; i < alinan; i++) printf("%02X ", rx[i]);
            printf("\n");
        }
    }
}