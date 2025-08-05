#include "entity.h"
#include "SDL.h"
#include <SDL_image.h>
#include <stdio.h>
#include <iostream>
#include <vector>

Entity::Entity(float p_x, float p_y, int width, int height, SDL_Texture* p_tex)
{
	x = p_x;
	y = p_y;
	tex = p_tex;
	currentFrame.x = 0;
	currentFrame.y = 0;
	currentFrame.w = width;
	currentFrame.h = height;

	pins.clear(); 
	pins.push_back({ (int)x , (int)(y + currentFrame.h / 2) }); 
	pins.push_back({ (int)(x + currentFrame.w), (int)(y + currentFrame.h / 2) });
}

float Entity::getX()
{
	return x;
}
float Entity::getY()
{
	return y;
}

float Entity::getValue()
{
	return value;
}

SDL_Texture* Entity::getTex()
{
	return tex;
}
SDL_Rect Entity::getCurrentFrame()
{
	return currentFrame;
}

bool Entity::ismouseinside(int MouseX, int MouseY)
{
	SDL_Rect rect = getCurrentFrame();
	float x = getX();
	float y = getY();
		return
		(
			MouseX <= x+rect.w && MouseX >= x
			&&
			MouseY <= y+rect.h && MouseY >= y
		);
}

std::vector<ConnectionPoint> Entity::getPins()
{
	return pins;
}

std::vector<ConnectionPoint> Entity::getPinValue()
{
	return pinvalue; 
}