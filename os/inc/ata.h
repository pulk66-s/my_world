#ifndef __OS_ATA_H__
#define __OS_ATA_H__

#include "types.h"

void ata_read(uint32_t lba, uint8_t count, void *buffer);

#endif
