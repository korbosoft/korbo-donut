#pragma once

#include <gccore.h>
#include "donut.h"

typedef enum {
	NOMENU = 0,
	MAIN,
	OPTIONS,
	FLAVORS,
	TOGGLE,
	MUSIC,
	GREETZ,
	MENU_COUNT
} Menu;

typedef struct {
	bool ooer;
	bool bcp;
	bool tim;
	bool wiilink;
	bool exit;
} MenuResult;

typedef struct {
	u8 itemCount;
	u8 defaultItem;
	Menu prevMenu;
} MenuSettings;

#define ITEMS_MAX 9

extern DonutOptions donutOptions;
extern MenuSettings menuSettings[MENU_COUNT];
extern MenuResult handle_general_menu_buttons(Menu *currentMenu, u8 *selected);
extern void render_info_menu(Menu *currentMenu, char *splash);
extern void render_general_menu(Menu menuType, u8 selected);
extern void render_options_menu(u8 selected);
