#include "Meteor.h"

meteor::meteor()
{
    // Используем относительный путь, чтобы работало у всех, 
    // но оставляю твой, если тебе так удобнее
    TextureObject.loadFromFile("D:/visual/birdSFML/image/asteroid.png");
    SpaceObject.setTexture(TextureObject);
    SpaceObject.setTextureRect(IntRect(262, 325, 45, 40));
    restart(1280.f, 720.f);
}

meteor::~meteor()
{
}

// Добавляем аргументы для ширины и высоты
void meteor::restart(float windowWidth, float windowHeight)
{
    newborn = true;
    float s = static_cast<float>(rand() % 20 + 10);

    // Спавним за правым краем текущего окна
    float x = static_cast<float>(rand() % (int)windowWidth + windowWidth);
    // Ограничиваем спавн по высоте относительно текущего окна
    float y = static_cast<float>(rand() % (int)(windowHeight - 200) + 100);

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

    // Если улетел далеко за левый край — рестарт
    if (SpaceObject.getPosition().x < -100) restart(1280.f, 720.f);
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
    return SpaceObject.getGlobalBounds().intersects(object);
}