#include "playermove.h"

void playermove(RectangleShape& player, Vector2f& moveRec)
{

    //Движение корабля
    player.move(moveRec);
    Vector2f pos = player.getPosition();

    if (pos.x > 1200) player.setPosition(1200, pos.y);
    if (pos.x < 50) player.setPosition(50, pos.y);
    if (pos.y > 670) player.setPosition(pos.x, 670);
    if (pos.y < 120) player.setPosition(pos.x, 120);

    if ((pos.x > 1200) && (pos.y < 120)) player.setPosition(1200, 120);
    if ((pos.x > 1200) && (pos.y > 670)) player.setPosition(1200, 670);
    if ((pos.x < 50) && (pos.y < 120)) player.setPosition(50, 120);
    if ((pos.x < 50) && (pos.y > 670)) player.setPosition(50, 670);
    if (pos.y > 670) player.setPosition(pos.x, 670);
    if (pos.y < 120) player.setPosition(pos.x, 120);

    //Движение космоса

}

void playeranim(Sprite& player, FrameAnim& FramePlAnim, int traffic)
{
    FramePlAnim.Frame += FramePlAnim.Step;
    player.setTextureRect(IntRect(0, FramePlAnim.Frame, 90, 90));
    if (traffic) if (FramePlAnim.Frame > 0) FramePlAnim.Step = -100;
    else FramePlAnim.Step = 0;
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
                Meteor[i].restart(); Correct(Canister, i, Meteor, nmeteor); break;
            }
        }
    }

    if (Canister.colllision(Meteor[i].getMeteorBounds())) {
        Meteor[i].restart();
        Correct(Canister, i, Meteor, nmeteor);
    }
}

void CorrectFull(Full& Canister, meteor* Meteor, int nmeteor)
{
    for (int i1 = 0; i1 < nmeteor; i1++)
    {
        if (Meteor[i1].colllision(Canister.getMeteorBounds()))
        {
            Canister.restart(); CorrectFull(Canister, Meteor, nmeteor);
        }
    }
}

string IntToStr(int number)
{
    ostringstream TextString;     // Объявили переменную
    TextString << number;         // Заносим в нее число очков
    return TextString.str();
}