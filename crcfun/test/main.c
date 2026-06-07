/**
 * @file    main.c
 * @brief   CRC8 and CRC16 verification test (values 0 ~ 15)
 * @note    Build: gcc -o test_crc main.c ../src/crc_fun.c -I.. -Wall -Wextra
 *          Or use MSVC: cl /Fe:test_crc.exe main.c ..\src\crc_fun.c /I..
 */

#include <stdio.h>
#include "inh/crc_fun.h"

int main(void)
{
    int i;

    printf("========================================\n");
    printf("  CRC-8 / CRC-16 Verification Test\n");
    printf("========================================\n\n");

    /*-------------------------------------------------------------------------
     * CRC-8 (polynomial 0x07, init 0x00)
     * Expected values verified against standard CRC-8/ITU
     *-------------------------------------------------------------------------*/
    printf("%-8s %-10s %-10s\n", "Input", "CRC8_bit", "CRC8_tbl");
    printf("--------  ----------  ----------\n");
    for (i = 0; i <= 15; i++)
    {
        uint8_t data = (uint8_t)i;
        uint8_t crc_bit = crc8_calculate(&data, 1u);
        uint8_t crc_tbl = crc8_calculate_table(&data, 1u);
        printf("0x%02X     0x%02X        0x%02X        %s\n",
               data, crc_bit, crc_tbl,
               (crc_bit == crc_tbl) ? "[OK]" : "[FAIL]");
    }

    /*-------------------------------------------------------------------------
     * CRC-16-CCITT (polynomial 0x1021, init 0xFFFF)
     *-------------------------------------------------------------------------*/
    printf("\n%-8s %-12s %-12s\n", "Input", "CRC16_bit", "CRC16_tbl");
    printf("--------  ------------  ------------\n");
    for (i = 0; i <= 15; i++)
    {
        uint8_t data = (uint8_t)i;
        uint16_t crc_bit = crc16_calculate(&data, 1u);
        uint16_t crc_tbl = crc16_calculate_table(&data, 1u);
        printf("0x%02X     0x%04X        0x%04X        %s\n",
               data, crc_bit, crc_tbl,
               (crc_bit == crc_tbl) ? "[OK]" : "[FAIL]");
    }

    /*-------------------------------------------------------------------------
     * CRC-16-MODBUS (polynomial 0x8005, init 0xFFFF)
     *-------------------------------------------------------------------------*/
    printf("\n%-8s %-12s\n", "Input", "CRC16_MODBUS");
    printf("--------  ------------\n");
    for (i = 0; i <= 15; i++)
    {
        uint8_t data = (uint8_t)i;
        uint16_t crc_mb = crc16_modbus_calculate(&data, 1u);
        printf("0x%02X     0x%04X\n", data, crc_mb);
    }

    /*-------------------------------------------------------------------------
     * Multi-byte test: "123456789" — a standard CRC check vector
     *-------------------------------------------------------------------------*/
    printf("\n========================================\n");
    printf("  Check Vector: \"123456789\" (9 bytes)\n");
    printf("========================================\n\n");

    {
        const uint8_t vec[] = "123456789";
        size_t len = 9u;

        printf("CRC-8  (0x07 init=0x00 bit) : 0x%02X  (expected 0xF4)\n",
               crc8_calculate(vec, len));
        printf("CRC-8  (0x07 init=0x00 tbl) : 0x%02X  (expected 0xF4)\n",
               crc8_calculate_table(vec, len));

        printf("CRC-16-CCITT (0x1021 init=0xFFFF bit) : 0x%04X  (expected 0x29B1)\n",
               crc16_calculate(vec, len));
        printf("CRC-16-CCITT (0x1021 init=0xFFFF tbl) : 0x%04X  (expected 0x29B1)\n",
               crc16_calculate_table(vec, len));

        printf("CRC-16-MODBUS(0x8005 init=0xFFFF)     : 0x%04X  (expected 0x4B37)\n",
               crc16_modbus_calculate(vec, len));
    }

    printf("\nDone.\n");
    return 0;
}
