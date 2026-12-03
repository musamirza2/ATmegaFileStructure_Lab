/* 
 * File:   fat_fs.h
 * Author: musam
 *
 * Created on December 2, 2026, 5:39 PM
 */

#ifndef FAT_FS_H
#define	FAT_FS_H

#include <stdint.h>

uint8_t mount_drive(uint8_t array[]);

uint32_t first_sector(uint32_t cluster_num);

uint32_t find_next_clus(uint32_t cluster_num, uint8_t array[]);


#endif	/* FAT_FS_H */

