#include "playermove.h"

// Добавили windowWidth и windowHeight
void playermove(RectangleShape& player, Vector2f& moveRec, float windowWidth, float windowHeight)
{
    player.move(moveRec);
    Vector2f pos = player.getPosition();
    Vector2f size = player.getSize();

    // Границы теперь динамические
    // Справа (ширина окна минус ширина игрока)
    if (pos.x > windowWidth - size.x) player.setPosition(windowWidth - size.x, pos.y);
    // Слева
    if (pos.x < 10) player.setPosition(10, pos.y);
    // Снизу (высота окна минус отступ под прогресс-бар)
    if (pos.y > windowHeight - 80) player.setPosition(pos.x, windowHeight - 80);
    // Сверху (отступ под верхнюю панель)
    if (pos.y < 100) player.setPosition(pos.x, 100);
}

void playeranim(Sprite& player, FrameAnim& FramePlAnim, int traffic)
{
    FramePlAnim.Frame += FramePlAnim.Step;
    player.setTextureRect(IntRect(0, FramePlAnim.Frame, 90, 90));
    if (traffic) {
        if (FramePlAnim.Frame > 0) FramePlAnim.Step = -100;
        else FramePlAnim.Step = 0;
    }
    else
    {
        if (FramePlAnim.Frame == 800) FramePlAnim.Step = 0;
        if (FramePlAnim.Frame <= 700) FramePlAnim.Step = 100;
    }
}

void Correct(Full& Canister, int i, meteor* Meteor, int nmeteor)
{
    for (int i1 = 0; i1 < nmeteor; i1++)
    {
        if (i1 != i)
        {
            if (Meteor[i1].colllision(Meteor[i].getMeteorBounds()))
            {
                // При рестарте в идеале тоже передавать размеры, 
                // но пока оставим базовый для совместимости
                Meteor[i].restart(1280.f, 720.f);
                Correct(Canister, i, Meteor, nmeteor);
                break;
            }
        }
    }

    if (Canister.colllision(Meteor[i].getMeteorBounds())) {
        Meteor[i].restart(1280.f, 720.f);
        Correct(Canister, i, Meteor, nmeteor);
    }
}

void CorrectFull(Full& Canister, meteor* Meteor, int nmeteor)
{
    for (int i1 = 0; i1 < nmeteor; i1++)
    {
        if (Meteor[i1].colllision(Canister.getMeteorBounds()))
        {
            Canister.restart();
            CorrectFull(Canister, Meteor, nmeteor);
        }
    }
}

string IntToStr(int number)
{
    ostringstream TextString;
    TextString << number;
    return TextString.str();
}