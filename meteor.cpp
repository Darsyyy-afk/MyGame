#include "Meteor.h"

meteor::meteor()            
{
	TextureObject.loadFromFile("D:/visual/birdSFML/image/asteroid.png");
	SpaceObject.setTexture(TextureObject);
	SpaceObject.setTextureRect(IntRect(262, 325, 45, 40));
	restart();
}

meteor::~meteor()          
{

}

void meteor::restart()   
{
	newborn = true;
	float s = static_cast<float>(rand() % 20 + 10);     
	float x = static_cast<float>(rand() % 1280 + 1280);  
	float y = static_cast<float>(rand() % 540 + 130);   
	SpaceObject.setPosition(Vector2f(x, y));
	SpaceObject.setScale(s / 20, s / 20);
	ix = rand() % 4;                                    
	iy = rand() % 5;                                     
	st = rand() % 2;	                                 

	PosBonus = SpaceObject.getPosition();
}

const FloatRect meteor::getMeteorBounds()
{
	return SpaceObject.getGlobalBounds();
}

void meteor::move(float& time)
{
	newborn = false;
	SpaceObject.move(static_cast<float>(-0.5 * time), 0);
	PosBonus = SpaceObject.getPosition();
	if (SpaceObject.getPosition().x < -60) restart();
}

void meteor::draw(RenderWindow& window)
{
	window.draw(SpaceObject);
}

void meteor::animathion()
{
	if (st > 0) {
		SpaceObject.setTextureRect(IntRect(xsp[ix], ysp[iy], 50, 45));
		ix += st;
		if (ix > 4) { ix = 0; iy++; if (iy > 5) iy = 0; }
	}
}

bool meteor::colllision(FloatRect object)
{
	if (SpaceObject.getGlobalBounds().intersects(object)) return true;

	return false;
}