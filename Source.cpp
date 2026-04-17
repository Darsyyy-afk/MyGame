#include "playermove.h"
#include "Full.h"
#include "meteor.h"
#include <iostream>
#include <SFML/Audio.hpp>

using namespace std;




int main()
{
    std::cout << "Программа запущена" << std::endl;

    srand(time(NULL));

    RenderWindow window(sf::VideoMode(1280, 720), L"Метеоритный налет");

    Image icon;
    if (!icon.loadFromFile("../image/bobr1.jpg"))
    {
        return 1;
    }
    else
    {
        window.setIcon(32, 32, icon.getPixelsPtr());
    }
    window.setFramerateLimit(60);
    //Пуля
    struct Bullet {
        RectangleShape shape;
        bool active = false;
        float speed = 800.0f;
        Vector2f direction;

        Bullet() {
            shape.setSize(Vector2f(15, 8));
            shape.setFillColor(Color::Yellow);
            shape.setOutlineColor(Color::White);
            shape.setOutlineThickness(1);
        }
    };
    // Шрифт 

    Font GameFont;

    if (!GameFont.loadFromFile("C:/Windows/Fonts/arial.ttf")) {
        std::cout << "Ошибка загрузки шрифта Arial" << std::endl;
        return 1;
    }



    Text textinfo;
    textinfo.setPosition(Vector2f(0, 40));
    textinfo.setFont(GameFont);
    textinfo.setCharacterSize(20);
    textinfo.setString(L" WASD - Управление кораблем\n Q - Пауза \n E - Музыка ВКЛ/ВЫКЛ \n R - Обмен поинтов на патроны 50:5 \n Space - Стрельба \n ESC - Меню управления");

    // Массив пуль (можно стрелять очередями)
    const int MAX_BULLETS = 20;
    Bullet bullets[MAX_BULLETS];

    // Таймер для задержки между выстрелами
    Clock shootClock;
    float shootDelay = 0.2f; // секунд между выстрелами

    //Земля
    Texture texEarth;
    if (!texEarth.loadFromFile("../image/earth.png")) return 33;
    RectangleShape Earth(Vector2f(500, 500));
    Earth.setTexture(&texEarth);
    Earth.setPosition(Vector2f(1100, 150));

    // Фоновая музыка
    bool mus = false;
    Music game_music;
    if (!game_music.openFromFile("../music/nyancat.mp3")) return 14;
    game_music.setLoop(true);
    Sound falsound, soundbonM, soundbonB, soundvic;
    SoundBuffer fal, bufM, bufB, vic;
    fal.loadFromFile("../music/faled1.wav");
    falsound.setBuffer(fal);
    bufM.loadFromFile("../music/bonusm.wav");
    soundbonM.setBuffer(bufM);
    bufB.loadFromFile("../music/bonusB.wav");
    soundbonB.setBuffer(bufB);
    vic.loadFromFile("../music/victoria.wav");
    soundvic.setBuffer(vic);

    Texture TextureInfoPanel;
    TextureInfoPanel.loadFromFile("../image/newpanel.png");
    RectangleShape GameInfoPanel(Vector2f(489, 113));
    GameInfoPanel.setTexture(&TextureInfoPanel);
    GameInfoPanel.setPosition(Vector2f(791, 0));

    //Поинты
    int Point = 0;

    //Топливо
    int pusk = 0;
    double tmpfull = 0;
    int full = 60;


    Text text_full, plusfull, text_pause, end_game, point, pyli;


    //Бар прогресса
    Texture Progress;
    Progress.loadFromFile("../image/progress.png");
    RectangleShape ProgressBar;
    ProgressBar.setSize(Vector2f(600, 20));
    ProgressBar.setTexture(&Progress);
    ProgressBar.setPosition(Vector2f(340, 700));


    //Пули
    int pylik = 20;
    pyli.setFont(GameFont);
    pyli.setFillColor(Color::Yellow);
    pyli.setCharacterSize(30);
    pyli.setPosition(990, 40);
    pyli.setString(L"20");
    Texture TextPyli;
    TextPyli.loadFromFile("../image/Pyla.png");
    RectangleShape Pyli;
    Pyli.setTexture(&TextPyli);
    Pyli.setPosition(1020, 40);
    Pyli.setSize(Vector2f(35, 35));

    //Кнопки меню

    Texture NewMenu;
    NewMenu.loadFromFile("../image/MenuSett.jpg");

    RectangleShape Settings;
    Settings.setSize(Vector2f(75, 75));
    Settings.setTexture(&NewMenu);
    Settings.setPosition(Vector2f(10, 10));


    Texture MenuSett;
    MenuSett.loadFromFile("../image/MenuSet.png");

    RectangleShape MenuSettings;
    MenuSettings.setPosition(Vector2f((1280 - 400) / 2, (720 - 550) / 2));
    MenuSettings.setSize(Vector2f(275, 475));
    MenuSettings.setTexture(&MenuSett);

    Texture Continue;
    Continue.loadFromFile("../image/continue.png");

    RectangleShape menuButton1;
    menuButton1.setPosition(Vector2f(478, 190));
    menuButton1.setSize(Vector2f(200, 50));
    menuButton1.setTexture(&Continue);

    Texture Menu;
    Menu.loadFromFile("../image/settings.png");

    RectangleShape menuButton2;
    menuButton2.setPosition(Vector2f(478, 260));
    menuButton2.setSize(Vector2f(200, 50));
    menuButton2.setTexture(&Menu);


    RectangleShape menuButton3;
    menuButton3.setPosition(Vector2f(478, 330));
    menuButton3.setSize(Vector2f(200, 50));
    menuButton3.setFillColor(Color::Red);

    Texture Exit;
    Exit.loadFromFile("../image/Exit.png");

    RectangleShape menuButton4;
    menuButton4.setPosition(Vector2f(478, 400));
    menuButton4.setSize(Vector2f(200, 50));
    menuButton4.setTexture(&Exit);
    bool exit = false;


    //Счетчик поинтов

    point.setFont(GameFont);
    point.setFillColor(Color::Green);
    point.setCharacterSize(30);
    point.setPosition(1100, 37);
    point.setString(L"0 очков");

    text_full.setFont(GameFont);
    text_full.setFillColor(Color::Green);
    text_full.setCharacterSize(30);
    text_full.setPosition(840, 40);
    text_full.setString("100Тонн");

    plusfull.setFont(GameFont);
    plusfull.setFillColor(Color::Green);
    plusfull.setCharacterSize(25);





    // Космос
    Texture TextureBackground;
    TextureBackground.loadFromFile("../image/space3.jpg");

    RectangleShape gamingbackground(Vector2f(1280, 720));
    gamingbackground.setTexture(&TextureBackground);

    RectangleShape gamingbackground2(Vector2f(1280, 720));
    gamingbackground2.setTexture(&TextureBackground);
    gamingbackground2.setPosition(Vector2f(1280, 0));

    //Иконка топлива
    Texture TextureToplivo;
    TextureToplivo.loadFromFile("../image/fulltoplivo.png");
    RectangleShape Toplivo;
    Toplivo.setSize(Vector2f(35, 35));
    Toplivo.setTexture(&TextureToplivo);
    Toplivo.setPosition(Vector2f(890, 40));


    // Движение корабля
    bool GameOver = false, GamePause = false;
    bool victory = false;
    bool Game = false;
    bool MenuSet = false;

    Vector2f pos;
    Clock clock, clockAnim, clockAnimMeteor, clockAnimText, victoryClock, fuelclock, pointoclock;
    float time, TimePlayer, TimeGamingBackGround, timeMeteor;

    //Создание корабля
    Vector2f moveRec(0, 0);
    Texture TexPlayer;
    TexPlayer.loadFromFile("../image/nyancat.png");
    RectangleShape player(Vector2f(50, 30));
    player.setTexture(&TexPlayer);
    player.setPosition(Vector2f(80, 380));

    //Реактивная струя
    int arrAnim[3]{ 2,37 , 67 };
    int Frame = 3, stepanim = -1;
    Texture herotexture;
    herotexture.loadFromFile("../image/sprayrain.png");
    Sprite herosprite;
    herosprite.setTexture(herotexture);
    herosprite.setTextureRect(IntRect(0, 100, 100, 31));

    // Взрыв
    FrameAnim DestructAnim;
    DestructAnim.Frame = 5;
    DestructAnim.Frame1 = 15;
    DestructAnim.Step = 100;
    DestructAnim.Step1 = 100;
    Texture texdest;
    texdest.loadFromFile("../image/boom1.png");
    Sprite destruction;
    destruction.setTexture(texdest);
    destruction.setTextureRect(IntRect(5, 15, 95, 80));
    destruction.scale(0.7, 0.7);

    //Метеориты
    meteor Meteor[12];
    int nMeteor = 12;

    //Радар
    CircleShape Rcircle(5.f);
    Rcircle.setFillColor(Color::Red);
    Rcircle.setOutlineThickness(2.f);
    Rcircle.setOutlineColor(Color(255, 155, 0));
    Rcircle.setPosition(350, 705);

    //Топливо
    Full Canister("../image/zapravka.png", 320, 320);
    bool minusfull = false;

    while (window.isOpen())
    {
        //Обновление поинтов


        time = clock.getElapsedTime().asMicroseconds();
        TimeGamingBackGround = time / 6000;
        TimePlayer = time / 2000;
        timeMeteor = time / 3000;
        clock.restart();

        if (fuelclock.getElapsedTime().asSeconds() >= 0.35f)
        {
            if (full > 0 && !GameOver && !victory && !GamePause)
            {
                full--;
            }
            fuelclock.restart();
        }

        // Обработка событий
        sf::Event event;
        while (window.pollEvent(event))
        {

            //Событие изменения окна
            if (event.Resized)
            {

            }


            if (event.type == sf::Event::MouseButtonPressed) {
                if (event.mouseButton.button == sf::Mouse::Left) {
                    sf::Vector2f mousePos(event.mouseButton.x, event.mouseButton.y);

                    if (Settings.getGlobalBounds().contains(mousePos)) {

                        MenuSet = !MenuSet;
                        GamePause = !GamePause;
                    }
                    if (MenuSet) {
                        if (menuButton1.getGlobalBounds().contains(mousePos))
                        {
                            MenuSet = !MenuSet;
                            GamePause = !GamePause;
                        }
                        if (menuButton4.getGlobalBounds().contains(mousePos))
                        {
                            window.close();
                        }
                    }
                }

            }
            if (event.type == sf::Event::Resized)
            {
                
            }

            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == Event::KeyPressed)
            {
                //Обменник
                if (event.key.code == Keyboard::R) {
                    if (Point >= 50)
                    {
                        pylik += 5;
                        Point -= 50;
                        pyli.setString(IntToStr(pylik));
                    }
                }


                if (event.key.code == Keyboard::Q) { GamePause = !GamePause; }
                if (event.key.code == Keyboard::Escape) Game = !Game;
                if (event.key.code == Keyboard::E)

                {
                    mus = !mus;
                    if (mus) game_music.play();
                    else game_music.stop();
                }

                // Стрельба по пробелу


                if (event.key.code == Keyboard::Space && !GameOver && !victory && !GamePause && full > 0 && pylik > 0)
                {

                    // Проверка задержки между выстрелами
                    if (shootClock.getElapsedTime().asSeconds() >= shootDelay) {
                        pylik--;
                        pyli.setString(IntToStr(pylik));
                        shootClock.restart();

                        // Ищем первую неактивную пулю
                        for (int i = 0; i < MAX_BULLETS; i++) {
                            if (!bullets[i].active) {
                                bullets[i].active = true;


                                bullets[i].shape.setPosition(
                                    player.getPosition().x + player.getSize().x, // правый край корабля
                                    player.getPosition().y + player.getSize().y / 2 - bullets[i].shape.getSize().y / 2 // центр по высоте
                                );

                                // Направление - вправо (перед кораблем)
                                bullets[i].direction = Vector2f(1, 0);

                            }
                        }
                    }
                }

                // Управление кораблем
                if (!victory && !GameOver) {


                    if ((event.key.code == Keyboard::S) || (event.key.code == Keyboard::Numpad5)) {
                        if (full > 0) {
                            moveRec.y = 0.5 * TimePlayer;
                            minusfull = true;
                        }
                    }
                    if ((event.key.code == Keyboard::W) || (event.key.code == Keyboard::Numpad8)) {
                        if (full > 0) {
                            moveRec.y = -0.5 * TimePlayer;
                            minusfull = true;
                        }
                    }
                    if ((event.key.code == Keyboard::A) || (event.key.code == Keyboard::Numpad4)) {
                        if (full > 0) {
                            moveRec.x = -0.5 * TimePlayer;
                            minusfull = true;
                        }
                    }
                    if ((event.key.code == Keyboard::D) || (event.key.code == Keyboard::Numpad6)) {
                        if (full > 0) {
                            moveRec.x = 0.5 * TimePlayer;
                            minusfull = true;
                        }
                    }


                }
            }
            else if (event.type == Event::KeyReleased)
            {
                if ((event.key.code == Keyboard::S) || (event.key.code == Keyboard::Numpad5))
                {
                    moveRec.y = 0; minusfull = false;
                }
                if ((event.key.code == Keyboard::W) || (event.key.code == Keyboard::Numpad8))
                {
                    moveRec.y = 0; minusfull = false;
                }
                if ((event.key.code == Keyboard::A) || (event.key.code == Keyboard::Numpad4))
                {
                    moveRec.x = 0;   minusfull = false;
                }
                if ((event.key.code == Keyboard::D) || (event.key.code == Keyboard::Numpad6))
                {
                    moveRec.x = 0;   minusfull = false;
                }
            }
        }



        // Обновление всех пуль 
        for (int i = 0; i < MAX_BULLETS; i++) {
            if (bullets[i].active) {
                // Движение пули - используем ваш time
                bullets[i].shape.move(
                    bullets[i].direction.x * bullets[i].speed * (time / 1000000.0f),
                    bullets[i].direction.y * bullets[i].speed * (time / 1000000.0f)
                );

                bool hit = false;

                // Проверка столкновения с метеоритами
                for (int j = 0; j < nMeteor; j++) {
                    if (Meteor[j].active && bullets[i].shape.getGlobalBounds().intersects(Meteor[j].getMeteorBounds())) {
                        // Пуля исчезает
                        bullets[i].active = false;

                        // Метеорит уничтожается
                        Meteor[j].restart();

                        // Начисляем очки
                        Point += 10 + rand() % 10;

                        hit = true;

                    }
                }


                // Проверка выхода за границы экрана ТОЛЬКО если не было попадания
                if (!hit && bullets[i].shape.getPosition().x > 1280) {
                    bullets[i].active = false;
                }
            }
        }




        // Проверка победы
        if (Rcircle.getPosition().x > 925 && !victory) {
            victory = true;
            game_music.stop();
            soundvic.play();
            victoryClock.restart();
        }

        if (victory) {
            // Победа - ждем 3 секунды и закрываем
            if (victoryClock.getElapsedTime() > seconds(3)) {
                window.close();
            }
        }
        else if (!GamePause)
        {
            if (GameOver)
            {
                if (clockAnimMeteor.getElapsedTime() > milliseconds(80))
                {
                    clockAnimMeteor.restart();
                    DestructAnim.Frame += DestructAnim.Step;
                    if (DestructAnim.Frame > 405)
                    {
                        DestructAnim.Frame1 += DestructAnim.Step1;
                        DestructAnim.Frame = 5;
                    }
                    if (DestructAnim.Frame1 > 415)
                    {
                        GameOver = false;
                        player.setPosition(Vector2f(80, 380));
                        for (int i = 0; i < nMeteor; i++) Meteor[i].restart();
                        Canister.restart();
                        pusk = 0;
                        Rcircle.setPosition(350, 705);
                        DestructAnim.Frame = 5;
                        DestructAnim.Frame1 = 15;
                        full = 60;
                        Point = 0;
                        pylik = 20;
                    }
                    else
                    {
                        destruction.setTextureRect(IntRect(DestructAnim.Frame, DestructAnim.Frame1, 95, 80));
                    }
                }
            }
            else
            {
                // Движение корабля
                playermove(player, moveRec);

                // Анимация струи
                if (clockAnim.getElapsedTime() > milliseconds(100))
                {
                    clockAnim.restart();
                    Frame += stepanim;
                    herosprite.setTextureRect(IntRect(0, arrAnim[Frame], 100, 28));
                    if (Frame == 0) stepanim = 1;
                    if (Frame == 2) stepanim = -1;
                }



                // Анимация метеоритов и движение радара
                if (clockAnimMeteor.getElapsedTime() > microseconds(80))
                {
                    clockAnimMeteor.restart();
                    for (int i = 0; i < nMeteor; i++) Meteor[i].animathion();

                    Rcircle.move(0.08, 0);

                }

                // Анимация текста
                if (clockAnimText.getElapsedTime() > milliseconds(50))
                {
                    clockAnimText.restart();
                    if (pusk > 0)
                    {
                        pusk--;
                        plusfull.move(0, -1);
                    }
                }

                herosprite.setPosition(Vector2f(player.getPosition().x - 83, player.getPosition().y - 2));




                // Движение фона
                gamingbackground.move(-0.2 * TimeGamingBackGround, 0);
                pos = gamingbackground.getPosition();
                if (pos.x < -1280) gamingbackground.setPosition(1280, pos.y);
                gamingbackground2.move(-0.2 * TimeGamingBackGround, 0);
                pos = gamingbackground2.getPosition();
                if (pos.x < -1280) gamingbackground2.setPosition(1280, pos.y);

                // Обработка метеоритов
                for (int i = 0; i < nMeteor; i++) {
                    if (Meteor[i].newborn) Correct(Canister, i, Meteor, nMeteor);
                    Meteor[i].move(timeMeteor);
                    if (Meteor[i].colllision(player.getGlobalBounds()))
                    {
                        falsound.play();
                        GameOver = true;
                        destruction.setPosition(player.getPosition().x, player.getPosition().y);
                        break;
                    }
                }

                // Топливо
                if (Canister.newborn) CorrectFull(Canister, Meteor, nMeteor);
                Canister.move(timeMeteor);

                // Заправка
                if (Canister.colllision(player.getGlobalBounds()))
                {
                    tmpfull = 10 + rand() % 30;
                    full += tmpfull;
                    if (tmpfull > 50) soundbonB.play();
                    else soundbonM.play();
                    plusfull.setString("+" + std::to_string((int)tmpfull));
                    plusfull.setPosition(Canister.getBonus().x, Canister.getBonus().y);
                    pusk = 40;
                    Canister.restart();
                }

                //Обновление счетчика
                point.setString(to_string(Point) + L" Очков");

                // Обновление текста топлива
                if (full >= 100) text_full.setFillColor(Color::Green);
                else if (full >= 50) text_full.setFillColor(Color::Yellow);
                else text_full.setFillColor(Color::Red);
                text_full.setString(std::to_string(full));
            }
        }
        end_game.setFont(GameFont);
        end_game.setFillColor(Color::Red);
        end_game.setCharacterSize(100);
        end_game.setString(L"Конец игры!!! " + to_string(Point));
        end_game.setPosition(300, 333);

        //ОТРИСОВКА
        window.clear();
        window.draw(gamingbackground);
        window.draw(gamingbackground2);




        // Отрисовка
        window.clear();


        window.draw(gamingbackground);
        window.draw(gamingbackground2);

        // Игровой процесс (если не выход)
        if (!exit && !Game) {
            // Победа
            if (victory) {
                window.draw(Earth);
                window.draw(end_game);
            }
            // Обычная игра
            else {
                // Игровые объекты
                window.draw(player);
                window.draw(herosprite);

                if (GameOver) {
                    window.draw(destruction);
                }
                else {
                    // Метеориты и топливо
                    for (int i = 0; i < nMeteor; i++) {
                        Meteor[i].draw(window);
                    }
                    Canister.draw(window);

                    if (pusk > 0) {
                        window.draw(plusfull);
                    }
                }

                // Пули
                for (int i = 0; i < MAX_BULLETS; i++) {
                    if (bullets[i].active) {
                        window.draw(bullets[i].shape);
                    }
                }

                // UI
                window.draw(Settings);
                window.draw(GameInfoPanel);
                window.draw(ProgressBar);
                window.draw(pyli);
                window.draw(Pyli);
                window.draw(Rcircle);
                window.draw(point);
                window.draw(text_full);
                window.draw(Toplivo);
            }

            // Меню (поверх всего)
            if (MenuSet) {
                window.draw(MenuSettings);
                window.draw(menuButton1);
                window.draw(menuButton2);
                window.draw(menuButton3);
                window.draw(menuButton4);
            }
        }
        else
        {

        }

        window.display();
    }

    return 0;
}
