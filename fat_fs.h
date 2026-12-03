/* 
 * File:   fat_fs.h
 * Author: musam
 *
 * Created on December 2, 2026, 5:39 PM
 */

#ifndef FAT_FS_H
#define	FAT_FS_H

#include <stdint.h>
#include "board.h"
#include "Drive_Values.h"

#define FATFS_MOUNT_OK     0
#define FATFS_MOUNT_ERROR  1


uint8_t mount_drive(FS_values_t *drive, uint8_t array[]);

uint32_t first_sector(FS_values_t * drive, uint32_t cluster_num);

uint32_t find_next_clus(FS_values_t * drive, uint32_t cluster_num, uint8_t array[]);


#endif	/* FAT_FS_H */

