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

/* When Cover Flow keeps the drive from sleeping: pictureflow's disk_hold.h */
#include <stdbool.h>

#include "disk_hold.h"

#include "check.h"

#define HZ 100

int main(void)
{
    /* while covers move or a slide is read, any drive is kept */
    check_case = "at work";
    CHECK(pf_holds_disk(true, false, false, 60 * HZ, HZ, false));
    CHECK(pf_holds_disk(false, true, false, 60 * HZ, HZ, false));
    CHECK(pf_holds_disk(true, false, false, 60 * HZ, HZ, true));

    /* flash costs next to nothing awake: kept 30 s after a use, lit */
    check_case = "flash at rest";
    CHECK(pf_holds_disk(false, false, true, 0, HZ, true));
    CHECK(pf_holds_disk(false, false, true, 29 * HZ, HZ, true));
    CHECK(!pf_holds_disk(false, false, true, 30 * HZ, HZ, true));
    CHECK(!pf_holds_disk(false, false, false, 0, HZ, true));

    /* a disk that spins is let go as soon as the covers rest: Disk Spindown
       then says how long it turns, as everywhere else */
    check_case = "a disk at rest";
    CHECK(!pf_holds_disk(false, false, true, 0, HZ, false));
    CHECK(!pf_holds_disk(false, false, true, 29 * HZ, HZ, false));
    CHECK(!pf_holds_disk(false, false, false, 0, HZ, false));
    check_case = NULL;
    return check_done("coverflow");
}
