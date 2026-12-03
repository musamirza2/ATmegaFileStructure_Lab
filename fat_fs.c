#include "fat_fs.h"
#include "Read_Sector.h"
#include "board.h"
#include "SDCard.h"
#include "Drive_Values.h"
#include "Directory_Functions.h"




uint8_t mount_drive(FS_values_t *drive, uint8_t array[]) {

    uint32_t volume_start;
    uint8_t first_byte;
    uint32_t results;
    
    if (drive == 0 || array == 0)
        return 1;  // mount error

    if (read_sector(0, 512, array) != FATFS_MOUNT_ERROR)
        return 1;

    first_byte = read_value_8(0, array);

    if (first_byte == 0xEB || first_byte == 0xE9) {
        volume_start = 0;
    } else {
        volume_start = read_value_32(0x1C6, array);
    }

    if (read_sector(volume_start, 512, array) != FATFS_MOUNT_ERROR)
        return 1;

    first_byte = read_value_8(0, array);
    if (first_byte != 0xEB && first_byte != 0xE9)
        return 1;  // BPB not found
    
    
    // BPB fields
    uint16_t BytesPerSec;
    uint8_t  SecPerClus;
    uint16_t RsvdSecCnt;
    uint8_t  NumberFATs;
    uint16_t RootEntryCount;
    uint16_t TotalSec16;
    uint16_t FATSize16;
    uint32_t TotalSec32;
    uint32_t FATSize32;
    uint32_t RootClus;

    // Calculated filesystem values
    uint32_t FATSize;
    uint32_t TotalSec;
    uint32_t RootDirSecs;
    uint32_t OverheadSecs;
    uint32_t DataSecs;
    uint32_t ClusterCount;
    uint8_t  FATtype;
    uint8_t  FATshift;
    uint32_t StartofFAT;
    uint32_t FirstDataSec;
    uint32_t FirstRootDirSec;
    
    // array now contains the BPB
    BytesPerSec     = read_value_16(0x0B, array);
    SecPerClus      = read_value_8 (0x0D, array);
    RsvdSecCnt      = read_value_16(0x0E, array);
    NumberFATs      = read_value_8 (0x10, array);
    RootEntryCount  = read_value_16(0x11, array);
    TotalSec16      = read_value_16(0x13, array);
    FATSize16       = read_value_16(0x16, array);
    TotalSec32      = read_value_32(0x20, array);
    FATSize32       = read_value_32(0x24, array);
    RootClus        = read_value_32(0x2C, array);
    
    // Read 512-byte sectors.
    if (BytesPerSec != 512 ||
        SecPerClus == 0 ||
        (SecPerClus & (SecPerClus - 1)) != 0 ||
        NumberFATs == 0 ||
        RsvdSecCnt == 0) {
        return FATFS_MOUNT_ERROR;
    }

    // FAT16 BPBs use FATSize16; FAT32 BPBs use FATSize32.
    FATSize  = (FATSize16 != 0) ? FATSize16 : FATSize32;
    TotalSec = (TotalSec16 != 0) ? TotalSec16 : TotalSec32;

    if (FATSize == 0 || TotalSec == 0)
        return FATFS_MOUNT_ERROR;

    RootDirSecs =
        (((uint32_t)RootEntryCount * 32UL) +
         (BytesPerSec - 1UL)) / BytesPerSec;

    OverheadSecs = (uint32_t)RsvdSecCnt
                 + ((uint32_t)NumberFATs * FATSize)
                 + RootDirSecs;

    if (TotalSec <= OverheadSecs)
        return FATFS_MOUNT_ERROR;

    DataSecs = TotalSec - OverheadSecs;
    ClusterCount = DataSecs / SecPerClus;

    // FAT type is determined from the data cluster count.
    if (ClusterCount < 4085UL) {
        return FATFS_MOUNT_ERROR;          // FAT12 is not supported
    } else if (ClusterCount < 65525UL) {
        FATtype  = FAT16;                  // 2 bytes per FAT entry
        FATshift = FAT16_shift;
    } else {
        FATtype  = FAT32;                  // 4 bytes per FAT entry
        FATshift = FAT32_shift;
    }

    StartofFAT   = volume_start + RsvdSecCnt;
    FirstDataSec = volume_start + OverheadSecs;

    if (FATtype == FAT32) {
        if (RootClus < 2)
            return FATFS_MOUNT_ERROR;

        FirstRootDirSec = FirstDataSec
                        + ((RootClus - 2) * SecPerClus);
    } else {
        // FAT16 root directory is a fixed area after the FAT copies.
        FirstRootDirSec = StartofFAT
                        + ((uint32_t)NumberFATs * FATSize);
    }

    // Save the values other filesystem functions need.
    drive->BytesPerSec      = BytesPerSec;
    drive->BytesPerSecShift = 9;           // 512 bytes = 2^9
    drive->SecPerClus       = SecPerClus;
    drive->FATtype          = FATtype;
    drive->FATshift         = FATshift;
    drive->RootDirSecs      = RootDirSecs;
    drive->StartofFAT       = StartofFAT;
    drive->FirstDataSec     = FirstDataSec;
    drive->FirstRootDirSec  = FirstRootDirSec;

    return FATFS_MOUNT_OK;
}



uint32_t first_sector(FS_values_t * drive, uint32_t cluster_num) {
    uint32_t sector;
    //special case for when cluster 0 is called
    if (cluster_num == 0) {
        sector = drive->FirstRootDirSec;
    } else {
        //oth. use equation to start at first data sector of a specified cluster
        sector = ((cluster_num-2) * drive->SecPerClus) + drive->FirstDataSec;
    }
    return sector;
}

uint32_t find_next_clus(FS_values_t * drive, uint32_t cluster_num, uint8_t array[]) {
    uint32_t sector;
    uint32_t entry_offset;
    uint32_t return_clus;
    uint32_t FAToffset = cluster_num*drive->FATtype;
    //step 1: find FAT sector number of the cluster
    sector = (FAToffset)/drive->BytesPerSec + drive->StartofFAT;
    
    //step 2: read FAT sector into SRAM
    read_sector(sector, drive->BytesPerSec, array);
    
    //step 3: determine the entry offset of the cluster within this sector
    entry_offset = (uint16_t)((FAToffset)&((drive->BytesPerSec)-1));
    
    //step 4: read the cluster entry
    //if fat32, just read_value_32 then bitwise AND to remove first 4 bits
    if (drive->FATtype == FAT32)
    {
        return_clus = (read_value_32(entry_offset,array)&0x0FFFFFFF);
    }
    //if fat16, read_values_16 typecast as uint32_t is needed to check for EOF
    else if (drive->FATtype == FAT16)
    {
        return_clus = (uint32_t)(read_value_16(entry_offset,array));
        if (return_clus == 0xFFFF)
        {
            return_clus = 0x0FFFFFFF;
        }
    }
    return return_clus;
}