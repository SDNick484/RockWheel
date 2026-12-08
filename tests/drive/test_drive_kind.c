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

/* Flash or a disk, by how soon the drive read after its power came on:
 * ata-flash.h, which ata.c asks */
#include <stdbool.h>

#include "ata-flash.h"

#include "check.h"

int main(void)
{
    check_case = "by power-on";
    /* nothing timed yet: a disk until it is known */
    CHECK(!ata_power_on_says_flash(0, 0, false));
    /* an iFlash from power off, and a disk's spin-up */
    CHECK(ata_power_on_says_flash(0, 700, false));
    CHECK(!ata_power_on_says_flash(0, 1500, false));
    CHECK(!ata_power_on_says_flash(0, FLASH_POWER_ON_MS, false));
    /* a drive that gives its rotation rate is a disk, however quick */
    CHECK(!ata_power_on_says_flash(4200, 700, false));
    /* "solid state" and "not reported" leave it to the time */
    CHECK(ata_power_on_says_flash(1, 700, false));

    /* a disk its owner has named stays one, whatever was timed: an old
       1.8-inch disk reports no rotation rate, and one quick read from
       power off would otherwise make it flash for good */
    check_case = "named a disk";
    CHECK(!ata_power_on_says_flash(0, 700, true));
    CHECK(!ata_power_on_says_flash(0, 1, true));
    CHECK(!ata_power_on_says_flash(0, 0, true));
    check_case = NULL;
    return check_done("drive");
}
