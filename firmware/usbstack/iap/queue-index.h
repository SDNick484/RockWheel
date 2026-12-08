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

/* An accessory's track index against the queue it is for. The index is the
 * wire's 32 bits, whatever the accessory put there; these are apart from
 * platform.c so that the host tests can build them (tests/iap). */
#ifndef IAP_QUEUE_INDEX_H
#define IAP_QUEUE_INDEX_H

#include <stdbool.h>
#include <stdint.h>

/* Where a queue just made of `inserted` songs starts for the index asked */
static inline int iap_new_queue_start(int start, int inserted) {
    return (start >= 0 && start < inserted) ? start : 0;
}

/* The index is of a song in the queue as it is, of `amount` songs */
static inline bool iap_index_in_queue(uint32_t index, int amount) {
    return amount > 0 && index < (uint32_t)amount;
}

#endif
