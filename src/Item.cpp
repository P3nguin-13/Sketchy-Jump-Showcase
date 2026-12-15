#include "Item.h"

//Replace all this stuff if we add sprites for the items
Item::Item(Vector2 p, float r, ItemTypes t) : pos{ p }, radius{ r }, type{ t } {
	if (type == ItemTypes::BOTTLECLOUD) {
		color = RED;
	}
	else if (type == ItemTypes::COOLSHOES) {
		color = BLUE;
	}
}

void Item::Draw() {
	DrawCircleV(pos, radius, color);
}