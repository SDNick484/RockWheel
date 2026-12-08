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

/* Whether the lists' covers may be asked of the drive now, apart from
 * list_covers.c so that the host tests can build it (tests/listcovers). */
#ifndef LIST_COVERS_DISK_H
#define LIST_COVERS_DISK_H

#include <stdbool.h>

/* flash: the drive is (disk_is_flash()).
 * active: it is on and awake (storage_disk_is_active()). */
static inline bool list_covers_may_ask(bool flash, bool active)
{
    return flash || active;
}

#endif
