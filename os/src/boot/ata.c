#include "ata.h"

static inline void outb(uint16_t port, uint8_t val)
{
    __asm__ volatile (
        "outb %0, %1"
        :: "a"(val), "Nd"(port)
    );
}

static inline uint8_t inb(uint16_t port)
{
    uint8_t val;
    __asm__ volatile (
        "inb %1, %0"
        : "=a"(val)
        : "Nd"(port)
    );
    return val;
}

static inline uint16_t inw(uint16_t port)
{
    uint16_t val;
    __asm__ volatile (
        "inw %1, %0"
        : "=a"(val)
        : "Nd"(port)
    );
    return val;
}

#define ATA_PRIMARY_DATA    0x1F0
#define ATA_PRIMARY_ERROR   0x1F1
#define ATA_PRIMARY_COUNT   0x1F2
#define ATA_PRIMARY_LBA_LO  0x1F3
#define ATA_PRIMARY_LBA_MID 0x1F4
#define ATA_PRIMARY_LBA_HI  0x1F5
#define ATA_PRIMARY_DRIVE   0x1F6
#define ATA_PRIMARY_STATUS  0x1F7
#define ATA_PRIMARY_CMD     0x1F7

#define ATA_STATUS_BSY  0x80    // busy
#define ATA_STATUS_DRQ  0x08    // data request ready
#define ATA_STATUS_ERR  0x01    // error

#define ATA_CMD_READ    0x20    // read sectors

static void ata_wait_ready(void)
{
    // attendre que BSY=0 et DRQ=1
    while (1) {
        uint8_t status = inb(ATA_PRIMARY_STATUS);
        if (status & ATA_STATUS_ERR)
            return;             // erreur — à gérer proprement plus tard
        if (!(status & ATA_STATUS_BSY) && (status & ATA_STATUS_DRQ))
            return;
    }
}

static void ata_wait_bsy(void)
{
    while (inb(ATA_PRIMARY_STATUS) & ATA_STATUS_BSY);
}

// lba    : secteur de départ (LBA28 — 28 bits max)
// count  : nombre de secteurs à lire
// buffer : destination en mémoire
void ata_read(uint32_t lba, uint8_t count, void *buffer)
{
    uint16_t *buf = (uint16_t *)buffer;

    ata_wait_bsy();

    // sélectionner le drive master + bits 27:24 du LBA
    outb(ATA_PRIMARY_DRIVE, 0xE0 | ((lba >> 24) & 0x0F));

    outb(ATA_PRIMARY_COUNT,  count);
    outb(ATA_PRIMARY_LBA_LO, (uint8_t)(lba));
    outb(ATA_PRIMARY_LBA_MID,(uint8_t)(lba >> 8));
    outb(ATA_PRIMARY_LBA_HI, (uint8_t)(lba >> 16));

    // envoyer la commande READ SECTORS
    outb(ATA_PRIMARY_CMD, ATA_CMD_READ);

    // lire chaque secteur
    for (int s = 0; s < count; s++) {
        ata_wait_ready();

        // un secteur = 512 octets = 256 mots de 16 bits
        for (int i = 0; i < 256; i++)
            buf[s * 256 + i] = inw(ATA_PRIMARY_DATA);
    }
}

