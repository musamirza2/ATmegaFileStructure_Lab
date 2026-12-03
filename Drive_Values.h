/* 
 * File:   Drive_Values.h
 * Author: Younger
 *
 * Created on November 18, 2024, 9:23 PM
 */

#ifndef DRIVE_VALUES_H
#define	DRIVE_VALUES_H

#include "peripherals.h"
//----------------- Typedefs ----------------------------------------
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
} FS_values_t;


extern FS_values_t drive_A;

/***********************************************************************
DESC: Returns a pointer to the global structure Drive_values to export to other files
INPUT: void
RETURNS: Pointer to the structure Drive_values
CAUTION: 
************************************************************************/

FS_values_t * export_drive_values(char drive_letter);






#endif	/* DRIVE_VALUES_H */

