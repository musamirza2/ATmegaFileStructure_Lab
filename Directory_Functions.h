#ifndef _Directory_Func_H
#define _Directory_Func_H

#include "Drive_Values.h"

//------- Public Constants  -----------------------------------------
#define FAT32 (4)
#define FAT16 (2)
#define FAT32_shift (2)
#define FAT16_shift (1)

#define Disk_Error (0xF0)
#define no_errors (0)
#define more_entries (0x8000)   
#define no_entry_found (0x80000000)  // msb set to indicate error
#define directory_bit  (0x10000000)  // lsb of first nibble (bit28)



// ------ Public function prototypes -------------------------------
/***********************************************************************
INPUT PARAMETERS: 
uint32_t Sector_num: Starting Sector of the directory
uint8_t *array_in: pointer to an array in SRAM used to read blocks from the SD card

DESC: Prints all short file name entries for a given directory 

RETURNS: uint16_t number of entries found in the directory
CAUTION: Supports FAT16, SD_shift must be set before using this function
************************************************************************/
uint16_t print_directory(FS_values_t * drive, uint32_t Sector_num, uint8_t * array_in);


/***********************************************************************
INPUT PARAMETERS: 
uint32_t Sector_num: Starting Sector of the directory
uint16_t Entry: Directory entry number to read the starting cluster
uint8_t *array_in: pointer to an array in SRAM used to read blocks from the SD card
 
DESC: Uses the same method as Print_Directory to locate short file names,
      but locates a specified entry and returns starting cluster number  

RETURNS: uint32_t with cluster in lower 28 bits.  Bit 28 set if this is 
         a directory entry, clear for a file.  Bit 31 set for error.
CAUTION: 
************************************************************************/
uint32_t read_dir_entry(FS_values_t * drive, uint32_t Sector_num, uint16_t Entry, uint8_t * array_in);



#endif