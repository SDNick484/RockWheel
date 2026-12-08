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

/* mp4.c's container reader against atoms nested without end: each level is
 * 8 bytes of the file and a call of read_mp4_container() in itself, on a
 * thread with a few KB of stack on the iPod.
 *
 *     test_mp4_depth <the codecs' fixtures> <a folder to write in>
 */
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "metadata.h"
#include "metadata_parsers.h"
#include "stubs.h"

#include "check.h"

/* misc.c's, which the parsers call and the tests don't link */
int string_option(const char *option, const char *const oplist[],
                  bool ignore_case)
{
    for (int i = 0; oplist[i] != NULL; i++)
        if ((ignore_case ? strcasecmp : strcmp)(oplist[i], option) == 0)
            return i;
    return -1;
}

static void put32(FILE *f, uint32_t v)
{
    fputc(v >> 24, f); fputc(v >> 16, f); fputc(v >> 8, f); fputc(v, f);
}

/* `levels` atoms of `type`, each holding the next and nothing else */
static void write_nested(const char *path, const char *type, uint32_t levels)
{
    FILE *f = fopen(path, "wb");
    if (!f) { perror(path); exit(2); }
    for (uint32_t i = 0; i < levels; i++)
    {
        put32(f, (levels - i) * 8);
        fwrite(type, 1, 4, f);
    }
    fclose(f);
}

static bool parse(const char *name)
{
    static struct mp3entry id3;
    memset(&id3, 0, sizeof(id3));
    int fd = open(name, O_RDONLY);
    if (fd < 0) { perror(name); exit(2); }
    bool ok = get_mp4_metadata(fd, &id3);
    close(fd);
    return ok;
}

int main(int argc, char **argv)
{
    char path[1024];
    if (argc != 3)
        return 2;

    /* a file as encoders write it still reads: its atoms are five deep */
    check_case = "fixture";
    simfs_root(argv[1]);
    CHECK(parse("/alac-16.m4a"));
    CHECK(parse("/alac-24-48k.m4a"));
    CHECK(parse("/aac-lc-128.m4a"));
    CHECK(parse("/he-aac-v1-48.m4a"));
    CHECK(parse("/he-aac-v2-32.m4a"));

    /* 200,000 levels are 1.6 MB of file; without a limit the host's stack
     * ends first, and the iPod's long before */
    simfs_root(argv[2]);
    static const char *const kinds[] = { "moov", "udta", "mdia", "stbl",
                                         "tref", "trak", "minf" };
    for (unsigned k = 0; k < sizeof(kinds) / sizeof(kinds[0]); k++)
    {
        check_case = kinds[k];
        snprintf(path, sizeof(path), "%s/nested.m4a", argv[2]);
        write_nested(path, kinds[k], 200000);
        CHECK(!parse("/nested.m4a"));
    }
    check_case = NULL;
    return check_done("mp4depth");
}
