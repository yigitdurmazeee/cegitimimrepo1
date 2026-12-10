#include <stdio.h>
#include <string.h>
#include "driver/spi_slave.h"
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

// VSPI pinleri (ESP32 klasik)
#define PIN_SCLK   18
#define PIN_MOSI   23
#define PIN_MISO   19
#define PIN_CS     5
#define RCV_HOST   SPI3_HOST     // VSPI

#define BUF_SIZE   64            // DMA'sız en fazla 64 bayt

void app_main(void)
{
    // 1. SPI hatları
    spi_bus_config_t buscfg = {
        .mosi_io_num   = PIN_MOSI,
        .miso_io_num   = PIN_MISO,
        .sclk_io_num   = PIN_SCLK,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
    };

    // 2. Slave ayarları
    spi_slave_interface_config_t slvcfg = {
        .mode         = 0,       // CPOL=0, CPHA=0 → STM32 ile aynı
        .spics_io_num = PIN_CS,
        .queue_size   = 1,
        .flags        = 0,
    };

    // CS boştayken HIGH kalsın
    gpio_set_pull_mode(PIN_CS, GPIO_PULLUP_ONLY);

    // 3. SPI slave başlat (DMA'sız → hizalama sorunu yok)
    ESP_ERROR_CHECK(spi_slave_initialize(RCV_HOST, &buscfg, &slvcfg, SPI_DMA_DISABLED));

    uint8_t rx[BUF_SIZE];
    uint8_t tx[BUF_SIZE] = {0};   // master'a geri gönderilecek bir şey yok
    spi_slave_transaction_t t;

    printf("ESP32 SPI slave hazir, veri bekleniyor...\n");

    while (1)
    {
        memset(rx, 0, sizeof(rx));
        memset(&t, 0, sizeof(t));
        t.length    = BUF_SIZE * 8;   // bit cinsinden en fazla
        t.rx_buffer = rx;
        t.tx_buffer = tx;

        // 4. CS düşüp tekrar kalkana kadar bekle (bir paket)
        ESP_ERROR_CHECK(spi_slave_transmit(RCV_HOST, &t, portMAX_DELAY));

        // 5. Paketi çöz: ilk bayt = uzunluk, sonrası = yazı
        int alinan = t.trans_len / 8;
        if (alinan < 1) continue;

        uint8_t len = rx[0];
        if (len > alinan - 1) len = alinan - 1;   // güvenlik

        printf("Alinan (%d bayt): %.*s\n", len, len, (char*)&rx[1]);
    }
}
