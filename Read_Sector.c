#include "SDCard.h"
#include "Read_Sector.h"
#include <stdint.h>



#define no_errors       0
#define No_Disk_Error   0
#define Disk_Error      1

typedef enum {
    FAT_TYPE_16,
    FAT_TYPE_32
} fat_type_t;


typedef struct
{
uint8_t SecPerClus;
uint8_t FATtype;
uint8_t BytesPerSecShift;
uint8_t FATshift;
uint16_t BytesPerSec;
uint32_t FirstRootDirSec;
uint32_t FirstDataSec;
uint32_t StartofFAT;
uint32_t RootDirSecs;

fat_type_t fat_type;
} FS_values_t;

static FS_values_t fs;

uint8_t read_sector(uint32_t sector_number,
                    uint16_t sector_size,
                    uint8_t *data) {
    
    uint8_t card_type = Return_SD_Card_Type();
    uint32_t command_argument;
    sd_card_error_t result;

    if (data == 0 || sector_size != 512u) {
        return Disk_Error;
    }

    if (card_type == High_Capacity) {
        command_argument = sector_number;
    } else if (card_type == Standard_Capacity) {
        if (sector_number > (0xFFFFFFFFUL / 512UL)) {
            return Disk_Error;
        }
        command_argument = sector_number * 512UL;
    } else {
        return Disk_Error;  // Card is unknown or not initialized
    }

    SD_Card_CS_set_value(&sd_cs, CS_ACTIVE);

    result = Send_Command(CMD17, command_argument);
    if (result == sd_no_errors) {
        result = Read_Block(sector_size, data);
    }

    SD_Card_CS_set_value(&sd_cs, CS_INACTIVE);

    return (result == sd_no_errors) ? No_Disk_Error : Disk_Error;
}

uint8_t read_value_8 (uint16_t offset, uint8_t array_name[]) {
    uint8_t return_val;
    uint8_t temp, i;
    return_val=0;
    for(i=0;i<4;i++) {
        temp=*(array_name+offset+(3-i));
        return_val=return_val<<8;
        return_val|=temp;
    }
    return return_val;
}

uint16_t read_value_16 (uint16_t offset, uint8_t array_name[]) {
    uint16_t return_val;
    uint8_t temp, i;
    return_val=0;
    for(i=0;i<4;i++) {
        temp=*(array_name+offset+(3-i));
        return_val=return_val<<8;
        return_val|=temp;
    }
    return return_val;
}


uint32_t read_value_32(uint16_t offset, uint8_t *array_name)
{
    uint32_t return_val;
    uint8_t temp, i;
    return_val=0;
    for(i=0;i<4;i++) {
        temp=*(array_name+offset+(3-i));
        return_val=return_val<<8;
        return_val|=temp;
    }
    return return_val;
}