#pragma once

#include <ogc/gx.h>

enum DonutSpecial {
	MAPPED,
	FROSTED,
	GHOSTLY,
	REFLECTIVE
};

enum DonutTexture {
	NOTEXTURE,
	RAINBOW,
	PASTEL,
	METAL,
	SPONGE,
	LSPONGE,
	JSPONGE,
	HOLO,
	FUR,
	FLASH,
	LOGO,
	CUSTOM
};

typedef struct {
	char name[13];
	GXColor top;
	GXColor bottom;
	GXColor vertex;
	enum DonutSpecial special;
	enum DonutTexture tex;
} Donut;

#define MAX_FLAVORS 60

static const Donut flavors[MAX_FLAVORS] = {
	{
		"Powdered",
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		MAPPED,
		NOTEXTURE
	},
	{
		"Lard Lad",
		{245, 128, 195, 255},
		{206, 137, 55, 255},
		{255, 255, 255, 255},
		FROSTED,
		NOTEXTURE
	},
	{
		"Chocolate",
		{112, 58, 42, 255},
		{255, 187, 98, 255},
		{255, 255, 255, 255},
		FROSTED,
		NOTEXTURE
	},
	{
		"Double Choco",
		{112, 58, 42, 255},
		{255, 187, 98, 255},
		{112, 58, 42, 255},
		MAPPED,
		NOTEXTURE
	},
	{
		"Magenta",
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		{255, 0, 255, 255},
		MAPPED,
		NOTEXTURE
	},
	{
		"Pn Butter",
		{181, 122, 72, 255},
		{206, 137, 55, 255},
		{255, 255, 255, 255},
		FROSTED,
		NOTEXTURE
	},
	{
		"Lemon",
		{242, 255, 122, 255},
		{255, 187, 98, 255},
		{255, 255, 255, 255},
		FROSTED,
		NOTEXTURE
	},
	{
		"Strawberry",
		{255, 113, 107, 255},
		{255, 187, 98, 255},
		{255, 255, 255, 255},
		FROSTED,
		NOTEXTURE
	},
	{
		"Apple",
		{245, 225, 144, 255},
		{255, 187, 98, 255},
		{255, 255, 255, 255},
		FROSTED,
		NOTEXTURE
	},
	{
		"Cherry",
		{255, 107, 117, 255},
		{255, 187, 98, 255},
		{255, 255, 255, 255},
		FROSTED,
		NOTEXTURE
	},
	{
		"Raspberry",
		{145, 19, 105, 255},
		{255, 187, 98, 255},
		{255, 255, 255, 255},
		FROSTED,
		NOTEXTURE
	},
	{
		"Mint Choco",
		{102, 237, 199, 255},
		{255, 187, 98, 255},
		{255, 255, 255, 255},
		FROSTED,
		NOTEXTURE
	},
	{
		"Vanilla",
		{255, 239, 176, 255},
		{255, 187, 98, 255},
		{255, 255, 255, 255},
		FROSTED,
		NOTEXTURE
	},
	{
		"Pumpkin",
		{255, 144, 0, 255},
		{255, 187, 98, 255},
		{255, 255, 255, 255},
		FROSTED,
		NOTEXTURE
	},
	{
		"Key Lime",
		{189, 255, 130, 255},
		{255, 187, 98, 255},
		{255, 255, 255, 255},
		FROSTED,
		NOTEXTURE
	},
	{
		"Taco Store",
		{1, 146, 135, 255},
		{206, 137, 55, 255},
		{255, 255, 255, 255},
		FROSTED,
		NOTEXTURE
	},
	{
		"Blueberry",
		{105, 110, 255, 255},
		{255, 187, 98, 255},
		{255, 255, 255, 255},
		FROSTED,
		NOTEXTURE
	},
	{
		"blueassberry",
		{0, 0, 255, 255},
		{255, 187, 98, 255},
		{255, 255, 255, 255},
		FROSTED,
		NOTEXTURE
	},
	{
		"Caramel",
		{203, 111, 57, 255},
		{255, 187, 98, 255},
		{255, 255, 255, 255},
		FROSTED,
		NOTEXTURE
	},
	{
		"Pistachio",
		{156, 255, 110, 255},
		{255, 187, 98, 255},
		{255, 255, 255, 255},
		FROSTED,
		NOTEXTURE
	},
	{
		"756 Green",
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		{61, 247, 86, 255},
		MAPPED,
		NOTEXTURE
	},
	{
		"Ponk",
		{230, 21, 76, 255},
		{255, 255, 255, 255},
		{230, 21, 76, 255},
		MAPPED,
		NOTEXTURE
	},
	{
		"Glazed",
		{255, 226, 187, 255},
		{255, 187, 98, 255},
		{255, 255, 255, 255},
		FROSTED,
		NOTEXTURE
	},
	{
		"Bagel",
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		{255, 187, 98, 255},
		MAPPED,
		NOTEXTURE
	},
	{
		"Gingerbread",
		{191, 119, 59, 255},
		{255, 255, 255, 255},
		{191, 119, 59, 255},
		MAPPED,
		NOTEXTURE
	},
	{
		"Ghost",
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		{255, 255, 255, 128},
		GHOSTLY,
		NOTEXTURE
	},
	{
		"Uranium-235",
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		{0, 255, 0, 255},
		REFLECTIVE,
		METAL
	},
	{
		"Rainbow",
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		REFLECTIVE,
		RAINBOW
	},
	{
		"Pastel",
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		REFLECTIVE,
		PASTEL
	},
	{
		"Chrome",
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		REFLECTIVE,
		METAL
	},
	{
		"valinine day",
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		{255, 0, 255, 255},
		REFLECTIVE,
		METAL
	},
	{
		"Gold",
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		{255, 224, 64, 255},
		REFLECTIVE,
		METAL
	},
	{
		"Diamond",
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		{94, 239, 255, 255},
		REFLECTIVE,
		METAL
	},
	{
		"Aluminum",
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		{224, 224, 255, 255},
		REFLECTIVE,
		METAL
	},
	{
		"Sponge",
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		MAPPED,
		SPONGE
	},
	{
		"Lovey Sponge",
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		MAPPED,
		LSPONGE
	},
	{
		"bloop Sponge",
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		MAPPED,
		JSPONGE
	},
	{
		"Holographic",
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		REFLECTIVE,
		HOLO
	},
	{
		"evil",
		{255, 0, 0, 255},
		{255, 255, 255, 255},
		{255, 0, 0, 255},
		REFLECTIVE,
		METAL
	},
	{
		"Fur",
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		MAPPED,
		FUR
	},
	{
		"Fur (Red)",
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		{255, 128, 128, 255},
		MAPPED,
		FUR
	},
	{
		"Fur (Orange)",
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		{255, 192, 128, 255},
		MAPPED,
		FUR
	},
	{
		"Fur (Yellow)",
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		{255, 255, 128, 255},
		MAPPED,
		FUR
	},
	{
		"Fur (Green)",
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		{128, 255, 128, 255},
		MAPPED,
		FUR
	},
	{
		"Fur (Blue)",
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		{128, 128, 255, 255},
		MAPPED,
		FUR
	},
	{
		"Fur (Pink)",
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		{255, 128, 255, 255},
		MAPPED,
		FUR
	},
	{
		"Fur (Gray)",
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		{128, 128, 128, 255},
		MAPPED,
		FUR
	},
	{
		"Fur (Brown)",
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		{128, 64, 32, 255},
		MAPPED,
		FUR
	},
	{
		"Flash",
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		REFLECTIVE,
		FLASH
	},
	{
		"Logo",
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		MAPPED,
		LOGO
	},
	{
		"B. Brome",
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		REFLECTIVE,
		CUSTOM
	},
	{
		"The Sludge",
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		MAPPED,
		CUSTOM
	},
	{
		"Shredded DVD",
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		{167, 189, 201, 255},
		MAPPED,
		CUSTOM
	},
	{
		"BruselSprout",
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		{36, 117, 32, 255},
		MAPPED,
		NOTEXTURE
	},
	{
		"Wii Blue",
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		{0, 162, 255, 255},
		MAPPED,
		NOTEXTURE
	},
	{
		"Soccer Ball",
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		MAPPED,
		NOTEXTURE
	},
	{
		"Basketball",
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		MAPPED,
		NOTEXTURE
	},
	{
		"Baseball",
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		MAPPED,
		NOTEXTURE
	},
	{
		"Tennisball",
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		{255, 255, 255, 255},
		MAPPED,
		NOTEXTURE
	}

};
