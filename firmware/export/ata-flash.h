/***************************************************************************
 *             __________               __   ___.
 *   Open      \______   \ ____   ____ |  | _\_ |__   _______  ___
 *   Source     |       _//  _ \_/ ___\|  |/ /| __ \ /  _ \  \/  /
 *   Jukebox    |    |   (  <_> )  \___|    < | \_\ (  <_> > <  <
 *   Firmware   |____|_  /\____/ \___  >__|_ \|___  /\____/__/\_ \
 *                     \/            \/     \/    \/            \/
 *
 * Copyright (C) 2026 Nick Andrade
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * as published by the Free Software Foundation; either version 2
 * of the License, or (at your option) any later version.
 *
 * This software is distributed on an "AS IS" basis, WITHOUT WARRANTY OF ANY
 * KIND, either express or implied.
 *
 ****************************************************************************/

/* Whether a drive is flash by how soon it read after its power came on
 * (ata.c), apart from the driver so that the host tests can build it
 * (tests/drive). */
#ifndef ATA_FLASH_H
#define ATA_FLASH_H

#include <stdbool.h>
#include <string.h>

/* A disk spins up first, in 1.5 s or more; flash has the sector in under a
   second */
#define FLASH_POWER_ON_MS 1000

/* rotation: IDENTIFY's word 217, the nominal rotation rate.
 * power_on_ms: the fastest read after power-on seen, 0 before one.
 * spins: the drive's owner has said it is a disk (drive.txt's "spins: yes"). */
static inline bool ata_digits(const char *s, int n)
{
    for (int i = 0; i < n; i++)
        if (s[i] < '0' || s[i] > '9')
            return false;
    return true;
}

/* The model in IDENTIFY's words 27-46 is one of the 1.8-inch hard drives
 * Apple fitted to the iPods Rockbox runs on: Toshiba's MKnnnnGA (as the
 * Video's MK3008GAL, MK6008GAH and MK8010GAH), Hitachi's HTC4 and Samsung's
 * HS. None of them gives its rotation rate, and one of them, an 80 GB
 * 5.5G's MK8010GAH, has read in 280 ms after its power came on: the time
 * alone would make them flash. id: the 256 words. */
static inline bool ata_model_is_ipod_disk(const unsigned short *id)
{
    char m[41];
    for (int i = 0; i < 20; i++)
    {
        m[2 * i] = id[27 + i] >> 8;
        m[2 * i + 1] = id[27 + i] & 0xff;
    }
    m[40] = '\0';
    if (!strncmp(m, "TOSHIBA MK", 10))
        return ata_digits(m + 10, 4) && !strncmp(m + 14, "GA", 2);
    if (!strncmp(m, "HTC4", 4))
        return ata_digits(m + 4, 1);
    if (!strncmp(m, "SAMSUNG HS", 10))
        return ata_digits(m + 10, 1);
    return false;
}

static inline bool ata_power_on_says_flash(unsigned short rotation,
                                           unsigned int power_on_ms,
                                           bool spins)
{
    if (spins)
        return false;
    /* one that says how fast it turns is a disk, however quick */
    if (rotation >= 0x0401 && rotation <= 0xfffe)
        return false;
    return power_on_ms && power_on_ms < FLASH_POWER_ON_MS;
}

#endif
