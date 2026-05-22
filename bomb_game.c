#include <stdio.h>
#include <stdint.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/select.h>
#include <gpiod.h>

#define CHIPNAME "/dev/gpiochip0"

#define CLK_PIN 25
#define DIO_PIN 24

#define AUTO_MODE 0x40
#define START_ADDR 0xC0
#define DISPLAY_ON_BRIGHTNESS 0x8F

#define START_TIME 30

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
        exit(1);
    }

    struct gpiod_line_settings *settings = gpiod_line_settings_new();
    if (!settings) {
        perror("Create line settings failed");
        exit(1);
    }

    gpiod_line_settings_set_direction(settings, GPIOD_LINE_DIRECTION_OUTPUT);
    gpiod_line_settings_set_output_value(settings, GPIOD_LINE_VALUE_INACTIVE);

    struct gpiod_line_config *line_config = gpiod_line_config_new();
    if (!line_config) {
        perror("Create line config failed");
        exit(1);
    }

    unsigned int offsets[2] = {CLK_PIN, DIO_PIN};

    if (gpiod_line_config_add_line_settings(line_config, offsets, 2, settings) < 0) {
        perror("Add line settings failed");
        exit(1);
    }

    struct gpiod_request_config *req_config = gpiod_request_config_new();
    if (!req_config) {
        perror("Create request config failed");
        exit(1);
    }

    gpiod_request_config_set_consumer(req_config, "tm1637_bomb_game");

    request = gpiod_chip_request_lines(chip, req_config, line_config);
    if (!request) {
        perror("Request GPIO lines failed");
        exit(1);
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

    // ACK 部分不讀取，只給時脈
    writeCLK(0);
    writeCLK(1);
    writeCLK(0);
}

void showFourDigitNum(int num) {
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

    // 固定四位數顯示，例如 0030、6666、8888
    for (int i = 0; i < 4; i++) {
        display_data[i] = segment_map[digits[i]];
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

// 等待使用者輸入，但最多只等 timeout_sec 秒
// 如果有輸入，回傳 1
// 如果沒有輸入，回傳 0
int getUserInputWithTimeout(int timeout_sec, int *guess) {
    fd_set readfds;
    struct timeval timeout;
    char buffer[100];

    FD_ZERO(&readfds);
    FD_SET(STDIN_FILENO, &readfds);

    timeout.tv_sec = timeout_sec;
    timeout.tv_usec = 0;

    int result = select(STDIN_FILENO + 1, &readfds, NULL, NULL, &timeout);

    if (result > 0) {
        if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
            *guess = atoi(buffer);
            return 1;
        }
    }

    return 0;
}

int main() {
    initialize();

    int remaining_time = START_TIME;
    int guess = 0;
    int success = 0;

    // 每次執行遊戲時，隨機產生 0~100 的答案
    srand(time(NULL));
    int answer = rand() % 101;

    printf("Bomb Game Start!\n");
    printf("Guess a number from 0 to 100.\n");
    printf("You have 30 seconds.\n");
    printf("Input your guess and press Enter.\n");
    printf("---------------------------------\n");
    printf("Guess: ");
    fflush(stdout);

    while (remaining_time >= 0) {
        // 七段顯示器顯示倒數秒數
        showFourDigitNum(remaining_time);

        // 每次只等待 1 秒，所以七段顯示器會持續倒數
        // Terminal 不會每秒印出倒數，避免干擾使用者輸入
        int has_input = getUserInputWithTimeout(1, &guess);

        if (has_input) {
            if (guess < 0 || guess > 100) {
                printf("Please enter 0~100.\n");
            } else if (guess == answer) {
                success = 1;
                break;
            } else if (answer > guess) {
                printf("> %d\n", guess);
            } else {
                printf("< %d\n", guess);
            }

            printf("Guess: ");
            fflush(stdout);
        }

        remaining_time--;
    }

    if (success) {
        // 拆彈成功，Terminal 顯示訊息，七段顯示器顯示 6666
        printf("\n恭喜拆除炸彈\n");

        showFourDigitNum(6666);
        sleep(3);
    } else {
        // 時間到，Terminal 顯示訊息，七段顯示器顯示 8888
        printf("\n來世再相見\n");
        printf("Answer was %d.\n", answer);

        showFourDigitNum(8888);
        sleep(3);
    }

    clearDisplay();
    end();

    return 0;
}