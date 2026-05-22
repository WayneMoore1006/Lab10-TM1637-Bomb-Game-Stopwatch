#include <stdio.h>
#include <stdint.h>
#include <unistd.h>
#include <gpiod.h>

#define CHIPNAME "/dev/gpiochip0"

#define CLK_PIN 25
#define DIO_PIN 24

#define AUTO_MODE 0x40
#define START_ADDR 0xC0
#define DISPLAY_ON_BRIGHTNESS 0x8F

struct gpiod_chip *chip;
struct gpiod_line_request *request;

uint8_t segment_map[10] = {
    0x3F, // 0
    0x06, // 1
    0x5B, // 2
    0x4F, // 3
    0x66, // 4
    0x6D, // 5
    0x7D, // 6
    0x07, // 7
    0x7F, // 8
    0x6F  // 9
};

void delay_us(int us) {
    usleep(us);
}

void writeCLK(int value) {
    gpiod_line_request_set_value(
        request,
        CLK_PIN,
        value ? GPIOD_LINE_VALUE_ACTIVE : GPIOD_LINE_VALUE_INACTIVE
    );
    delay_us(5);
}

void writeDIO(int value) {
    gpiod_line_request_set_value(
        request,
        DIO_PIN,
        value ? GPIOD_LINE_VALUE_ACTIVE : GPIOD_LINE_VALUE_INACTIVE
    );
    delay_us(5);
}

void initialize() {
    chip = gpiod_chip_open(CHIPNAME);
    if (!chip) {
        perror("Open gpiochip failed");
        return;
    }

    struct gpiod_line_settings *settings = gpiod_line_settings_new();
    if (!settings) {
        perror("Create line settings failed");
        return;
    }

    gpiod_line_settings_set_direction(settings, GPIOD_LINE_DIRECTION_OUTPUT);
    gpiod_line_settings_set_output_value(settings, GPIOD_LINE_VALUE_INACTIVE);

    struct gpiod_line_config *line_config = gpiod_line_config_new();
    if (!line_config) {
        perror("Create line config failed");
        return;
    }

    unsigned int offsets[2] = {CLK_PIN, DIO_PIN};

    if (gpiod_line_config_add_line_settings(line_config, offsets, 2, settings) < 0) {
        perror("Add line settings failed");
        return;
    }

    struct gpiod_request_config *req_config = gpiod_request_config_new();
    if (!req_config) {
        perror("Create request config failed");
        return;
    }

    gpiod_request_config_set_consumer(req_config, "tm1637");

    request = gpiod_chip_request_lines(chip, req_config, line_config);
    if (!request) {
        perror("Request GPIO lines failed");
        return;
    }

    writeCLK(0);
    writeDIO(0);

    gpiod_request_config_free(req_config);
    gpiod_line_config_free(line_config);
    gpiod_line_settings_free(settings);
}

void end() {
    if (request) {
        gpiod_line_request_release(request);
    }

    if (chip) {
        gpiod_chip_close(chip);
    }
}

void startWrite() {
    writeCLK(1);
    writeDIO(1);
    writeDIO(0);
}

void stopWrite() {
    writeCLK(0);
    writeDIO(0);
    writeCLK(1);
    writeDIO(1);
}

void writeByte(uint8_t byte) {
    for (int i = 0; i < 8; i++) {
        writeCLK(0);
        writeDIO(byte & 0x01);
        writeCLK(1);
        byte >>= 1;
    }

    // ACK 部分這裡不讀取，只給時脈
    writeCLK(0);
    writeCLK(1);
    writeCLK(0);
}

void showNum(int num) {
    int digits[4] = {0};
    uint8_t display_data[4] = {0};

    if (num < 0) {
        num = 0;
    }

    if (num > 9999) {
        num = 9999;
    }

    digits[3] = num % 10;
    num /= 10;

    digits[2] = num % 10;
    num /= 10;

    digits[1] = num % 10;
    num /= 10;

    digits[0] = num % 10;

    int leading = 1;

    for (int i = 0; i < 4; i++) {
        if (digits[i] != 0 || i == 3) {
            leading = 0;
        }

        if (leading) {
            display_data[i] = 0x00;
        } else {
            display_data[i] = segment_map[digits[i]];
        }
    }

    startWrite();
    writeByte(AUTO_MODE);
    stopWrite();

    startWrite();
    writeByte(START_ADDR);

    for (int i = 0; i < 4; i++) {
        writeByte(display_data[i]);
    }

    stopWrite();

    startWrite();
    writeByte(DISPLAY_ON_BRIGHTNESS);
    stopWrite();
}

void clearDisplay() {
    startWrite();
    writeByte(AUTO_MODE);
    stopWrite();

    startWrite();
    writeByte(START_ADDR);

    for (int i = 0; i < 4; i++) {
        writeByte(0x00);
    }

    stopWrite();

    startWrite();
    writeByte(DISPLAY_ON_BRIGHTNESS);
    stopWrite();
}

int main() {
    initialize();

    for (int i = 1000; i >= 0; i -= 100) {
        showNum(i);
        sleep(1);
    }

    clearDisplay();
    end();

    return 0;
}