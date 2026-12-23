#pragma once

#include "file.h"

extern FileList *playlist;

extern void music_play(const char *filename);
extern void music_init(char *title_display);
extern void music_tick(void);
extern void music_pause(void);
extern void music_free(void);
