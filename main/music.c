#include <stdlib.h>
#include <ogc/conf.h>
#include <string.h>
#include <ctype.h>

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
static bool stereo = false;
static bool inited = false;

static bool ends_with(const char *s, const char *suffix) {
	size_t s_len = strlen(s);
	size_t suf_len = strlen(suffix);
	if (s_len < suf_len)
		return false;

	const char *p = s + (s_len - suf_len);
	for (size_t i = 0; i < suf_len; i++) {
		if (tolower((unsigned char)p[i]) != tolower((unsigned char)suffix[i]))
			return false;
	}
	return true;
}

static bool is_file_flac(const char *filename) {
	if (filename == NULL)
		return false;

	const char *dot = strrchr(filename, '.');
	if (dot == NULL)
		return false;

	return ends_with(dot, ".flac");
}

static bool is_title_empty(const char *title) {
	if (!title || title[0] == '\0') return true;

	const size_t length = strlen(title);
	for (size_t i = 0; i < length; i++) {
		if (title[i] != ' ') return false;
	}
	return true;
}

void music_play(const char *filename) {
	FILE *f = nullptr;
	if (filename)
		f = file_open(filename, "rb");

	if (f) {
		fseek(f, 0, SEEK_END);
		long moduleSize = ftell(f);
		rewind(f);

		if (moduleSize <= 0) {
			file_close(f);
			return;
		}

		if (inited)
			GRRMOD_End();

		if (module)
			free(module);

		module = (u8 *)malloc((size_t)moduleSize);
		if (!module) {
			file_close(f);
			return;
		}

		size_t readBytes = fread(module, 1, (size_t)moduleSize, f);
		file_close(f);
		if (readBytes == 0) {
			free(module);
			module = nullptr;
			return;
		}

		if (is_file_flac(filename)) {
			GRRMOD_InitMA(stereo);
		} else {
			GRRMOD_InitMOD(stereo);
		}
		inited = true;
		GRRMOD_SetMOD(module, readBytes);
	} else {
		if (inited)
			GRRMOD_End();
		GRRMOD_InitMOD(stereo);
		inited = true;
		GRRMOD_SetMOD(music, sizeof(music));
		currentSong = -1;
	}

	char *title = GRRMOD_GetSongTitle();
	char *realname = strdup(file_basename(filename));
	strip_ext(realname);
	format_info("Song: ", is_title_empty(title) ? realname : title, title_pointer, true);
	free(realname);
	GRRMOD_Stop();
	GRRMOD_Start();
}

void music_init(char *title_display) {
	title_pointer = title_display;
	playlist = create_file_list();
	file_find(playlist, "music/", "*", FNM_PATHNAME);

	stereo = SYS_GetSoundMode();

	music_play((playlist && playlist->filenames) ? playlist->filenames[0] : nullptr);
}

void music_tick(void) {
	if (!inited || !playlist || playlist->count <= 0 || !playlist->filenames) {
		return;
	}

	if (GRRMOD_GetLoopCount() > 0) {
		if (currentSong != -1) {
			if (++currentSong >= playlist->count)
				currentSong = 0;
			if (playlist->filenames[currentSong])
				music_play(playlist->filenames[currentSong]);
		}
	}
}

void music_free(void) {
	if (module) {
		free(module);
		module = nullptr;
	}
	free_file_list(playlist);
	if (inited) {
		GRRMOD_End();
		inited = false;
	}
}
