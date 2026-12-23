#include <stdlib.h>
#include <ogc/conf.h>
#include <string.h>
#include <grrmod-xmp.h>

#include <aesndlib.h>

#include "music.h"

#include "text.h"

const unsigned char music[] = {
	#embed "music.it"
};

// static bool paused = false;
static u8 *module = nullptr;
FileList *playlist = nullptr;
static char *title_pointer;
static int currentSong = 0;

static bool is_title_empty(const char *title) {
	if (title[0] == '\0') return true;

	const int length = strlen(title) - 1;
	bool isAllSpaces = false;
	for (int i = 0; i < length; i++) {
		isAllSpaces |= (title[i] == ' ');
	}
	return isAllSpaces;
}

void music_play(const char *filename) {
	FILE *f = nullptr;
	if (filename)
		f = file_open(filename, "rb");

	if (f) {
		fseek(f, 0, SEEK_END);
		size_t moduleSize = ftell(f);
		rewind(f);

		if (module)
			free(module);

		module = (u8 *)malloc(moduleSize);

		fread(module, 1, moduleSize, f);

		GRRMOD_SetMOD(module,moduleSize);
		file_close(f);
	} else {
		GRRMOD_SetMOD(music, sizeof(music));
		currentSong = -1;
	}

	char *title = GRRMOD_GetSongTitle();
	format_info("Song: ", is_title_empty(title) ? "Untitled" : title, title_pointer, true);

	GRRMOD_Stop();
	GRRMOD_Start();
}

void music_init(char *title_display) {
	title_pointer = title_display;

	playlist = create_file_list();
	file_find(playlist, "music/", "*", FNM_PATHNAME);

	GRRMOD_Init(SYS_GetSoundMode()); // check for mono

	music_play((playlist && playlist->filenames) ? playlist->filenames[0] : nullptr);
}

void music_tick(void) {
	if (GRRMOD_GetLoopCount() > 0) {
		if (currentSong != -1) {
			if (playlist) {
				if (++currentSong >= playlist->count)
					currentSong = 0;
				if (playlist->filenames) {
					if (playlist->filenames[0])
						music_play(playlist->filenames[currentSong]);
				}
			}
		}
	}
}

void music_free(void) {
	if (module)
		free(module);
	free_file_list(playlist);
	GRRMOD_End();
}

inline void music_pause(void) {
	GRRMOD_Pause();
}
