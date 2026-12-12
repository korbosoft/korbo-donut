#pragma once

extern void music_play(const char *filename);
extern void music_init(char *title_display);
extern void music_tick();
extern void music_pause(const bool pause);
extern void music_free(void);
