#pragma once
#include <SFML/Graphics.hpp>
#include "meteor.h"
#include "Full.h"
#include <sstream>
#include <string>

using namespace sf;
using namespace std;

struct FrameAnim
{
	int Frame = 0;
	int Step = 100;
	int Frame1 = 0; 
	int Step1 = 100;
};

//Движение космического корабля
void playermove(RectangleShape& player, Vector2f& moveRec, float windowWidth, float windowHeight);

//Анимации
void playeranim(Sprite& player, FrameAnim& FramePlAnim, int traffic);
// Проверка на совпадение координат метеор
void Correct(Full& canister, int i, meteor* Meteor, int nmeteor);
// Проверка на совпадение координат канистры с топливом
void CorrectFull (Full& canister,  meteor* Meteor, int nmeteor);

//Приведение целых чисел к строкам
string IntToStr(int number);