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

/* Whether the lists' covers may be asked of the drive: list_covers_disk.h */
#include <stdbool.h>

#include "list_covers_disk.h"

#include "check.h"

int main(void)
{
    /* flash wakes in 35-50 ms and is asked whenever covers lack */
    check_case = "flash";
    CHECK(list_covers_may_ask(true, true));
    CHECK(list_covers_may_ask(true, false));

    /* a disk that spins is asked while it turns, and not woken for covers:
       a spin-up is 2-3 s of the battery's most costly use for pictures the
       wheel may have turned past by then */
    check_case = "a disk that spins";
    CHECK(list_covers_may_ask(false, true));
    CHECK(!list_covers_may_ask(false, false));
    check_case = NULL;
    return check_done("listcovers");
}
