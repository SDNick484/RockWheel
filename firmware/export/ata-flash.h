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

/* A disk spins up first, in 1.5 s or more; flash has the sector in under a
   second */
#define FLASH_POWER_ON_MS 1000

/* rotation: IDENTIFY's word 217, the nominal rotation rate.
 * power_on_ms: the fastest read after power-on seen, 0 before one.
 * spins: the drive's owner has said it is a disk (drive.txt's "spins: yes"). */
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
