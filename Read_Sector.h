/* 
 * File:   Read_Sector.h
 * Author: musam
 *
 * Created on December 2, 2026, 4:49 PM
 */

#ifndef READ_SECTOR_H
#define	READ_SECTOR_H


#include <stdint.h>
/**/
uint8_t read_sector(uint32_t sector_number,
                    uint16_t sector_size,
                    uint8_t *data);


uint8_t read_value_8 (uint16_t offset, uint8_t array_name[]);
uint16_t read_value_16 (uint16_t offset, uint8_t array_name[]);
uint32_t read_value_32 (uint16_t offset, uint8_t array_name[]);


#endif	/* READ_SECTOR_H */

