/**
 * @file    crc_fun.h
 * @brief   CRC8 and CRC16 calculation functions header
 * @details Provides embedded-friendly CRC calculation APIs.
 *          Supports CRC-8 (polynomial 0x07) and CRC-16-CCITT (polynomial 0x1021).
 */

#ifndef CRC_FUN_H
#define CRC_FUN_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/*===========================================================================
 * CRC-8
 *===========================================================================*/

/**
 * @brief   Calculate CRC-8 (polynomial 0x07, initial value 0x00)
 * @param   data    Pointer to input data buffer
 * @param   len     Length of data in bytes
 * @return  8-bit CRC value
 */
uint8_t crc8_calculate(const uint8_t *data, size_t len);

/**
 * @brief   Calculate CRC-8 with table-driven method (faster)
 * @param   data    Pointer to input data buffer
 * @param   len     Length of data in bytes
 * @return  8-bit CRC value
 */
uint8_t crc8_calculate_table(const uint8_t *data, size_t len);

/*===========================================================================
 * CRC-16
 *===========================================================================*/

/**
 * @brief   Calculate CRC-16-CCITT (polynomial 0x1021, initial value 0xFFFF)
 * @param   data    Pointer to input data buffer
 * @param   len     Length of data in bytes
 * @return  16-bit CRC value
 */
uint16_t crc16_calculate(const uint8_t *data, size_t len);

/**
 * @brief   Calculate CRC-16-CCITT with table-driven method (faster)
 * @param   data    Pointer to input data buffer
 * @param   len     Length of data in bytes
 * @return  16-bit CRC value
 */
uint16_t crc16_calculate_table(const uint8_t *data, size_t len);

/**
 * @brief   Calculate CRC-16-MODBUS (polynomial 0x8005, initial value 0xFFFF)
 * @param   data    Pointer to input data buffer
 * @param   len     Length of data in bytes
 * @return  16-bit CRC value
 */
uint16_t crc16_modbus_calculate(const uint8_t *data, size_t len);

#ifdef __cplusplus
}
#endif

#endif /* CRC_FUN_H */
