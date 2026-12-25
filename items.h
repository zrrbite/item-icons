// Every icon, in sheet order. Add a model function, then a row here.
#pragma once
#include "items_first.h"

const Item ITEMS[] = {
	{"sword", sword_at, sword},
	{"axe", battleaxe_at, battleaxe},
	{"morningstar", morningstar_at, morningstar},
	{"shield", shield_at, shield},
	{"helm", helm_at, helm},
	{"potion_red", flask_at, flask},
	{"potion_blue", vial_at, vial, {.liq = {.08f, .32f, .95f}, .hot = {.35f, .85f, 1.0f}, .level = .28f}},
	{"scroll", scroll_at, scroll},
	{"tome", tome_at, tome},
	{"ring", ring_at, ring, {.gem = {.95f, .05f, .10f}}},
	{"amulet", amulet_at, amulet},
	{"pouch", pouch_at, pouch},
};
