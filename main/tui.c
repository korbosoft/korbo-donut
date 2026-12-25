#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <gccore.h>

#include "tui.h"
#include "music.h"
#include "text.h"
#include "strings.h"
#include "input.h"
#include "flavors.h"

#define CLS()				print("\x1b[2J")
#define RESET_COLOR()		print("\x1b[0;0;0m")
#define COLOR_MENU_BOX()	RESET_COLOR(); print("\x1b[0;96;104m")
#define COLOR_SELECTED()	RESET_COLOR(); print("\x1b[7;93;44m")
#define COLOR_TEXT()		RESET_COLOR(); print("\x1b[0;97;44m")
#define COLOR_TITLE()		RESET_COLOR(); print("\x1b[4;97;44m")
#define COLOR_HIGHLIGHT()		RESET_COLOR(); print("\x1b[0;93;44m")

#define STRING_ONOFF(B)		(B) ? "On" : "Off"

static MenuResult ret;
static u8 prevSelected = 0;
static u8 scroll = 0;
DonutOptions donutOptions;
static bool *toggleVar = nullptr;

MenuSettings menuSettings[MENU_COUNT] = {
	{0, 0, NOMENU},	 // NOMENU (here for spacing)
	{4, 1, NOMENU},	 // MAIN
	{4, 1, MAIN},	 // OPTIONS
	{7, 1, OPTIONS}, // FLAVORS
	{2, 1, OPTIONS}, // TOGGLE
	{7, 1, MAIN},	 // MUSIC
	{4, 4, MAIN}	 // GREETZ
};

typedef void (*MenuActionFn)(Menu *currentMenu, u8 *selected);

static u8 playlist_visible_count(void) {
	u8 itemCount = menuSettings[MUSIC].itemCount;
	if (!playlist || playlist->count <= 0) return 0;
	return (playlist->count < itemCount) ? (u8)playlist->count : itemCount;
}

static void select_default(u8 currentMenu, u8 *selected) {
	prevSelected = *selected;
	*selected = menuSettings[currentMenu].defaultItem;
}

static void select_toggle(u8 *selected) {
	prevSelected = *selected;
	*selected = *toggleVar ? 1 : 2;
}

static void select_flavor(u8 *selected) {
	prevSelected = *selected;
	u8 target = donutOptions.flavor + 1;
	u8 itemCount = menuSettings[FLAVORS].itemCount;

	if (target <= itemCount) {
		scroll = 0;
		*selected = target;
	} else {
		u8 maxScroll = (MAX_FLAVORS > itemCount) ? (u8)(MAX_FLAVORS - itemCount) : 0;
		u8 desired = (u8)(target - itemCount);
		scroll = (desired > maxScroll) ? maxScroll : desired;
		*selected = itemCount;
	}
}

static void select_song(u8 *selected) {
	prevSelected = *selected;
	u8 itemCount = menuSettings[MUSIC].itemCount;

	if (!playlist || playlist->count <= 0) {
		scroll = 0;
		*selected = 1;
		return;
	}

	int idx = donutOptions.songIndex;
	if (idx < 0) idx = 0;
	if (idx >= playlist->count) idx = playlist->count - 1;

	u8 target = (u8)(idx + 1);
	if (target <= itemCount) {
		scroll = 0;
		*selected = target;
	} else {
		u8 maxScroll = (u8)(playlist->count - itemCount);
		u8 desired = (u8)(target - itemCount);
		scroll = (desired > maxScroll) ? maxScroll : desired;
		*selected = itemCount;
	}
}

static void restore_selection(u8 *selected) {
	*selected = prevSelected ? prevSelected : 1;
}

static void common_back(Menu *currentMenu, u8 *selected) {
	Menu prevMenu = menuSettings[*currentMenu].prevMenu;
	if (prevMenu != NOMENU) {
		restore_selection(selected);
	} else {
		*selected = menuSettings[NOMENU].defaultItem;
	}
	*currentMenu = prevMenu;
}

static void main_options(Menu *currentMenu, u8 *selected) {
	*currentMenu = OPTIONS;
	select_default(*currentMenu, selected);
}

static void main_music(Menu *currentMenu, u8 *selected) {
	*currentMenu = MUSIC;
	select_song(selected);
}

static void main_greetz(Menu *currentMenu, u8 *selected) {
	*currentMenu = GREETZ;
	select_default(*currentMenu, selected);
}

static void options_flavor(Menu *currentMenu, u8 *selected) {
	*currentMenu = FLAVORS;
	select_flavor(selected);
}

static void options_sprinkles(Menu *currentMenu, u8 *selected) {
	*currentMenu = TOGGLE;
	toggleVar = &(donutOptions.doSprinkles);
	select_toggle(selected);
}

static void options_renderer(Menu *currentMenu, u8 *selected) {
	*currentMenu = TOGGLE;
	toggleVar = &(donutOptions.renderingType);
	select_toggle(selected);
}

static void toggle_off(Menu *currentMenu, u8 *selected) {
	*toggleVar = false;
	common_back(currentMenu, selected);
}

static void toggle_on(Menu *currentMenu, u8 *selected) {
	*toggleVar = true;
	common_back(currentMenu, selected);
}

static void main_exit(Menu *currentMenu, u8 *selected) {
	(void)currentMenu;
	(void)selected;
	ret.exit = true;
}

static void greetz_wiilink(Menu *currentMenu, u8 *selected) {
	(void)currentMenu;
	(void)selected;
	ret.wiilink = true;
}

static void greetz_ooer(Menu *currentMenu, u8 *selected) {
	(void)currentMenu;
	(void)selected;
	ret.ooer = true;
}

static void greetz_timcord(Menu *currentMenu, u8 *selected) {
	(void)currentMenu;
	(void)selected;
	ret.tim = true;
}

static void greetz_bcp(Menu *currentMenu, u8 *selected) {
	(void)currentMenu;
	(void)selected;
	ret.bcp = true;
}

static const MenuActionFn menu_actions[MENU_COUNT][ITEMS_MAX] = {
	[MAIN] = {
		main_options,
		main_music,
		main_greetz,
		main_exit
	},
	[OPTIONS] = {
		options_flavor,
		options_sprinkles,
		options_renderer
	},
	[TOGGLE] = {
		toggle_on,
		toggle_off
	},
	[GREETZ] = {
		greetz_ooer,
		greetz_bcp,
		greetz_timcord,
		greetz_wiilink
	}
};

static void handle_flavor_select(u8 *selected) {
	if ((*selected > 0) && (*selected - 1 + scroll < MAX_FLAVORS))
		donutOptions.flavor = *selected - 1 + scroll;
}

static void handle_playlist_select(u8 *selected) {
	if (!playlist || playlist->count <= 0 || *selected == 0) return;
	int idx = (int)(*selected - 1 + scroll);
	if (idx >= 0 && idx < playlist->count) {
		donutOptions.songIndex = idx;
		music_play(playlist->filenames[idx]);
	}
}

static void handle_menu_specific_buttons(Menu *currentMenu, u8 *selected) {
	if (*currentMenu < MENU_COUNT && *selected > 0 && (*selected - 1) < ITEMS_MAX) {
		if (*currentMenu == FLAVORS) {
			common_back(currentMenu, selected);
			return;
		}
		if (*currentMenu == MUSIC) {
			handle_playlist_select(selected);
			common_back(currentMenu, selected);
			return;
		}
		MenuActionFn action = menu_actions[*currentMenu][*selected - 1];
		if (action != nullptr) {
			action(currentMenu, selected);
		}
	}
}

MenuResult handle_general_menu_buttons(Menu *currentMenu, u8 *selected) {
	u8 itemCount = menuSettings[*currentMenu].itemCount;

	ret.ooer = false;
	ret.bcp = false;
	ret.tim = false;
	ret.wiilink = false;
	ret.exit = false;

	if (BUTTON_UP) {
		if (*selected > 1) {
			(*selected)--;
		} else if (*currentMenu == FLAVORS) {
			u8 visible = (MAX_FLAVORS < itemCount) ? MAX_FLAVORS : itemCount;
			if (scroll > 0) {
				scroll--;
				*selected = 1;
			} else {
				scroll = (MAX_FLAVORS > visible) ? (u8)(MAX_FLAVORS - visible) : 0;
				*selected = visible ? visible : 1;
			}
		} else if (*currentMenu == MUSIC) {
			u8 visible = playlist_visible_count();
			if (visible == 0) {
				scroll = 0;
				*selected = 1;
			} else if (scroll > 0) {
				scroll--;
				*selected = 1;
			} else {
				scroll = (playlist->count > visible) ? (u8)(playlist->count - visible) : 0;
				*selected = visible;
			}
		} else {
			*selected = itemCount;
		}
	} else if (BUTTON_DOWN) {
		u8 maxVisible = itemCount;
		if (*currentMenu == FLAVORS && MAX_FLAVORS < itemCount) {
			maxVisible = MAX_FLAVORS;
		} else if (*currentMenu == MUSIC) {
			maxVisible = playlist_visible_count();
		}

		if (maxVisible == 0) {
			scroll = 0;
			*selected = 1;
		} else if (*selected < maxVisible) {
			(*selected)++;
		} else if (*currentMenu == FLAVORS) {
			if (scroll + maxVisible < MAX_FLAVORS) {
				scroll++;
				*selected = maxVisible;
			} else {
				scroll = 0;
				*selected = 1;
			}
		} else if (*currentMenu == MUSIC) {
			if (scroll + maxVisible < (u8)playlist->count) {
				scroll++;
				*selected = maxVisible;
			} else {
				scroll = 0;
				*selected = 1;
			}
		} else {
			*selected = 1;
		}
	} else if (BUTTON_A) {
		if (*currentMenu == FLAVORS) {
			handle_flavor_select(selected);
		}
		handle_menu_specific_buttons(currentMenu, selected);
	} else if (BUTTON_B) {
		common_back(currentMenu, selected);
	}
	return ret;
}

inline void gotoxy(u8 x, u8 y) {
	printf("\x1b[%u;%uH", (y) < 1 ? 1 : (y), (x) < 1 ? 1 : (x));
}

static char *menu_options[] = {
	"Flavor: ",
	"Sprinkles: ",
	"Legacy Style: "
};

static char *menu_toggle[] = {
	"On",
	"Off"
};

static char *menu_greetz[] = {
	"/r/Ooer",
	"BCP",
	"Timcord",
	"WiiLink"
};

static char *menu_main[] = {
	"Options",
	"Music",
	"Greetings",
	"Exit"
};

static char *menu_info[] = {
	"Originally based off \"Wii Donut\" by emilydaemon",
	"Written, and otherwise created by Korbo Q. Lamp (Korbosoft)",
	"Press A to toggle manual (controlled by sticks)"
};

static void draw_tui_window(u8 startX, u8 startY, u8 width, u8 height, const char* title) {
	COLOR_MENU_BOX();

	gotoxy(startX, startY);
	print("╔");
	for (u8 i = 0; i < width - 2; i++) print("═");
	print("╗");

	for (u8 i = 1; i < height - 1; i++) {
		gotoxy(startX, startY + i);
		print("║");
		COLOR_TEXT();
		for (u8 j = 0; j < width - 2; j++) print(" ");
		COLOR_MENU_BOX();
		print("║");
	}

	gotoxy(startX, startY + height - 1);
	print("╚");
	for (u8 i = 0; i < width - 2; i++) print("═");
	print("╝");

	if (title) {
		gotoxy(startX + 2, startY + 1);
		COLOR_TITLE();
		print(title);
	}

	RESET_COLOR();
}

void render_info_menu(Menu *currentMenu, char *splash) {
	draw_tui_window(1, 22, 78, 6, "Korbo's Donut Shop v"VERSION" :3");
	gotoxy(34, 23);
	COLOR_HIGHLIGHT();
	print(splash);
	COLOR_TEXT();
	for (u8 i = 0; i < 3; i++) {
		gotoxy(3, 24 + i);
		print(menu_info[i]);
	}
	gotoxy(54, 26);
	print((*currentMenu == NOMENU) ? STRING_PRESSSTART : STRING_PRESSB);
	RESET_COLOR();
}

void render_toggle_menu(u8 selected) {
	u8 startX, startY, width, height;
	char title[13];

	width = 16;
	height = 6;

	if (toggleVar == &(donutOptions.doSprinkles)) {
		strcpy(title, "Sprinkles");
	} else if (toggleVar == &(donutOptions.renderingType)) {
		strcpy(title, "Legacy Style");
	} else {
		strcpy(title, "Placeholder");
	}

	startX = (78 - width) / 2;
	startY = (28 - height) / 2;
	draw_tui_window(startX, startY, width, height, title);
	for (u8 i = 0; i < 2; i++) {
		if (selected > 0 && i == selected - 1) {
			COLOR_SELECTED();
		} else {
			COLOR_TEXT();
		}
		gotoxy(startX + 2, startY + 2 + i);
		print(menu_toggle[i]);
	}
	RESET_COLOR();
}

void render_playlist_menu(u8 selected) {
	u8 startX, startY, width, height;
	u32 itemCount = menuSettings[MUSIC].itemCount;

	width = 34;
	height = 12;

	startX = (78 - width) / 2;
	startY = (28 - height) / 2;
	draw_tui_window(startX, startY, width, height, "Playlist");

	if (!playlist || playlist->count <= 0) {
		COLOR_TEXT();
		gotoxy(startX + 2, startY + 3);
		print("No tracks found.");
	} else {
		u8 visible = playlist_visible_count();
		for (u8 i = scroll; i < scroll + visible; i++) {
			if (i >= playlist->count) break;
			if (selected > 0 && i == (selected - 1 + scroll)) {
				COLOR_SELECTED();
			} else if (i == donutOptions.songIndex) {
				COLOR_HIGHLIGHT();
			} else {
				COLOR_TEXT();
			}
			gotoxy(startX + 2, startY + 3 + i - scroll);
			print(playlist->filenames[i] ? file_basename(playlist->filenames[i]) : "filename is null???");
		}

		COLOR_TEXT();
		if (scroll > 0) {
			gotoxy(startX + 2, startY + 2);
			print("\xf9\xf9\xf9\xf9\xf9\xf9\xf9\xf9\xf9\xf9\xf9\xf9");
		}
		if (scroll + itemCount < (u8)playlist->count) {
			gotoxy(startX + 2, startY + height - 2);
			print("\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa");
		}
	}
	RESET_COLOR();
}

void render_flavor_menu(u8 selected) {
	u8 startX, startY, width, height;
	u8 itemCount = menuSettings[FLAVORS].itemCount;

	width = 16;
	height = 12;

	startX = (78 - width) / 2;
	startY = (28 - height) / 2;
	draw_tui_window(startX, startY, width, height, "Flavors");
	u8 visible = (MAX_FLAVORS < itemCount) ? MAX_FLAVORS : itemCount;
	for (u8 i = scroll; i < scroll + visible; i++) {
		if (i >= MAX_FLAVORS) break;
		if (selected > 0 && i == (selected - 1 + scroll)) {
			COLOR_SELECTED();
		} else {
			COLOR_TEXT();
		}
		gotoxy(startX + 2, startY + 3 + i - scroll);
		print(flavors[i].name);
	}

	COLOR_TEXT();
	if (scroll > 0) {
		gotoxy(startX + 2, startY + 2);
		print("\xf9\xf9\xf9\xf9\xf9\xf9\xf9\xf9\xf9\xf9\xf9\xf9");
	}
	if (scroll + itemCount < MAX_FLAVORS) {
		gotoxy(startX + 2, startY + height - 2);
		print("\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa");
	}
	RESET_COLOR();
}

void render_general_menu(Menu menuType, u8 selected) {
	u8 startX, startY, width, height;
	u8 itemCount;
	char **items = nullptr;
	char title[77];

	switch (menuType) {
		default:
			width = 16;
			height = 8;
			strcpy(title, "Placeholder");
			items = menu_greetz;
			break;
		case MAIN:
			width = 14;
			height = 8;
			strcpy(title, "Main Menu");
			items = menu_main;
			break;
		case OPTIONS:
			render_options_menu(selected);
			break;
		case FLAVORS:
			render_options_menu(0);
			render_flavor_menu(selected);
			break;
		case MUSIC:
			render_options_menu(0);
			render_playlist_menu(selected);
			break;
		case TOGGLE:
			render_options_menu(0);
			render_toggle_menu(selected);
			break;
		case GREETZ:
			width = 20;
			height = 10;
			strcpy(title, "Greetings To...");
			items = menu_greetz;
			break;
	}
	if (items) {
		itemCount = menuSettings[menuType].itemCount;

		startX = (78 - width) / 2;
		startY = (28 - height) / 2;
		draw_tui_window(startX, startY, width, height, title);
		for (u8 i = 0; i < itemCount; i++) {
			if (selected > 0 && i == selected - 1) {
				COLOR_SELECTED();
			} else {
				COLOR_TEXT();
			}
			gotoxy(startX + 2, startY + 2 + i);
			print(items[i]);
		}
		RESET_COLOR();
	}
}

void render_options_menu(u8 selected) {
	draw_tui_window(1, 21, 78, 7, "Options");
	for (u8 i = 0; i < 3; i++) {
		if (selected > 0 && i == selected - 1) {
			COLOR_SELECTED();
		} else {
			COLOR_TEXT();
		}
		gotoxy(3, 23 + i);
		print(menu_options[i]);
		switch (i) {
			case 0:
				print(flavors[donutOptions.flavor].name);
				break;
			case 1:
				print(STRING_ONOFF(donutOptions.doSprinkles));
				break;
			case 2:
				print(STRING_ONOFF(donutOptions.renderingType));
				break;
		}
	}
	COLOR_TEXT();
	gotoxy(54, 26);
	print("    Press B to go back.");
	RESET_COLOR();
}
