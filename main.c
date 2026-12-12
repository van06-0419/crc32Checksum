#include <stdio.h>
#include <stdint.h>
#include <string.h>

// Определение параметров варианта 12
#define CRC32_POLY   0x04C11DB7U  // Порождающий полином
#define CRC32_INIT   0xFFFFFFFFU  // Начальное значение регистра
#define CRC32_XOROUT 0xFFFFFFFFU  // Маска инвертирования результата

// 1. Классический (побитовый) алгоритм (прямой / со сдвигом влево)
uint32_t crc32_bitwise(const uint8_t *data, size_t length) {
    uint32_t crc = CRC32_INIT;

    for (size_t i = 0; i < length; i++) {
        // Помещаем текущий байт данных в старший байт 32-битного регистра (биты 24..31)
        crc ^= ((uint32_t)data[i] << 24);

        // Побитовая обработка 8 бит текущего байта
        for (int bit = 0; bit < 8; bit++) {
            if (crc & 0x80000000U) {
                // Если старший бит равен 1, сдвигаем влево на 1 бит и выполняем сложение по модулю 2 (XOR) с полиномом
                crc = (crc << 1) ^ CRC32_POLY;
            } else {
                // Если старший бит равен 0, выполняем только сдвиг влево на 1 бит
                crc <<= 1;
            }
        }
    }

    // По условию варианта 12 результат инвертируется (операция XOR с 0xFFFFFFFF)
    return crc ^ CRC32_XOROUT;
}

// Генерация таблицы поиска из 256 элементов для прямого табличного алгоритма
void generate_crc32_table(uint32_t table[256]) {
    for (uint32_t i = 0; i < 256; i++) {
        uint32_t crc = i << 24;
        for (int bit = 0; bit < 8; bit++) {
            if (crc & 0x80000000U) {
                crc = (crc << 1) ^ CRC32_POLY;
            } else {
                crc <<= 1;
            }
        }
        table[i] = crc;
    }
}

// 2. Прямой табличный алгоритм (побайтовое вычисление)
uint32_t crc32_table_lookup(const uint8_t *data, size_t length, const uint32_t table[256]) {
    uint32_t crc = CRC32_INIT;

    for (size_t i = 0; i < length; i++) {
        // Извлекаем старший байт регистра, выполняем XOR с текущим байтом данных и получаем индекс в таблице
        uint8_t table_index = (uint8_t)((crc >> 24) ^ data[i]);
        // Сдвигаем регистр влево на 1 байт и выполняем XOR с остатком из таблицы
        crc = (crc << 8) ^ table[table_index];
    }

    // По условию варианта 12 результат инвертируется
    return crc ^ CRC32_XOROUT;
}

int main(void) {
    // Сообщение для вычисления CRC (можно заменить на любую произвольную строку)
    const char *message = "123456789";
    size_t len = strlen(message);

    // Предварительный расчёт таблицы поиска
    uint32_t crc_table[256];
    generate_crc32_table(crc_table);

    // Вычисление CRC32 обоими алгоритмами
    uint32_t res_bitwise = crc32_bitwise((const uint8_t *)message, len);
    uint32_t res_table   = crc32_table_lookup((const uint8_t *)message, len, crc_table);

    // Вывод результатов
    printf("=== Результаты вычисления CRC-32 (Вариант 12) ===\n");
    printf("Входное сообщение (ASCII) : \"%s\"\n", message);
    printf("Длина сообщения (байт)    : %zu\n", len);
    printf("Побитовый алгоритм CRC32  : 0x%08X\n", res_bitwise);
    printf("Табличный алгоритм CRC32  : 0x%08X\n", res_table);

    if (res_bitwise == res_table) {
        printf("Статус проверки           : Результаты обоих алгоритмов полностью совпадают!\n");
    } else {
        printf("Статус проверки           : Результаты не совпадают, проверьте параметры!\n");
    }

    return 0;
}
