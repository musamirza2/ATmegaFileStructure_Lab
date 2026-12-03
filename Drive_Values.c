#include "Drive_Values.h"


FS_values_t drive_A;

/***********************************************************************
DESC: Returns a pointer to the global structure Drive_values to export to other files
INPUT: void
RETURNS: Pointer to the structure Drive_values
CAUTION: 
************************************************************************/

FS_values_t * export_drive_values(char drive_letter)
{
    FS_values_t *drive;
    if('A'==drive_letter)
    {
        drive=&drive_A;
    }
    return drive;
}


