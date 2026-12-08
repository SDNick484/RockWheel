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

/* When Cover Flow keeps the drive from sleeping, apart from pictureflow.c so
 * that the host tests can build it (tests/coverflow). */
#ifndef PF_DISK_HOLD_H
#define PF_DISK_HOLD_H

#include <stdbool.h>

/* how long after its last use flash is kept awake while the screen is lit */
#define PF_FLASH_HOLD_S 30

/* animating, loading: covers move, or a slide is being read.
 * lit: the screen is.
 * since_use: ticks since Cover Flow was last used; hz: ticks a second.
 * flash: the drive is (disk_is_flash()). */
static inline bool pf_holds_disk(bool animating, bool loading, bool lit,
                                 long since_use, long hz, bool flash)
{
    return animating || loading
        || (flash && lit && since_use < PF_FLASH_HOLD_S * hz);
}

#endif
