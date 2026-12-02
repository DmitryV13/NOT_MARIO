#pragma once
#include "common/Environment.h"
#include "common/TextureManager.h"
#include "game/Warehouse.h"
#include "ui/InterfaceItem.h"
#include "ui/enums/INTERFACE_ITEM_TYPE.h"

using namespace::sf;

class ImageInfo : public InterfaceItem {
protected:
	RectangleShape shape;//*2
	Text text { Environment::defaultFont };
	Sprite src_img{ Environment::dummyTexture };//*2
	Vector2f position;
public:
	ImageInfo();
	ImageInfo(float x, float y, string text_, int text_size, Font* font, TextureManager* t_manager, int index, string name);
	ImageInfo(float x, float y, int text_, int text_size, Font* font, TextureManager* t_manager, int index, string name);

	FloatRect getLocalBounds() override;
	FloatRect getGlobalBounds() override;

	virtual void setPosition(Vector2f new_position);
	void setPositionX(float x) override;
	void setPositionY(float y) override;
	void setText(float text_);
	void setBackgroundColor(Color color);

	void changePosition(float offset_x, float offset_y) override;

	void update(Vector2f mouse_pos, FloatRect view_cords) override;
	void render(sf::RenderTarget* target) override;
};

