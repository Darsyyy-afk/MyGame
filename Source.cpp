#include "playermove.h"
#include "Full.h"
#include "meteor.h"
#include <iostream>
#include <SFML/Audio.hpp>
#include <string> 
#include <fstream>   
#include <vector>    
#include <algorithm> 
#include <sstream>

using namespace std;
using namespace sf;

// --- СИСТЕМА ПОЛЬЗОВАТЕЛЕЙ ---
struct User {
    string username;
    string password;
    vector<int> topScores;
};

enum AppState { LOGIN_SCREEN, MAIN_MENU_SCREEN, GAME_SCREEN, STATS_SCREEN };
AppState currentAppState = LOGIN_SCREEN;

vector<User> allUsers;
User* currentUser = nullptr;

void saveToFile() {
    ofstream file("database.txt");
    for (const auto& u : allUsers) {
        file << u.username << " " << u.password;
        for (int s : u.topScores) file << " " << s;
        file << endl;
    }
    file.close();
}

void loadFromFile() {
    ifstream file("database.txt");
    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        User u;
        ss >> u.username >> u.password;
        int score;
        while (ss >> score) u.topScores.push_back(score);
        allUsers.push_back(u);
    }
    file.close();
}

void updatePlayerScore(int newScore) {
    if (!currentUser) return;
    currentUser->topScores.push_back(newScore);
    sort(currentUser->topScores.rbegin(), currentUser->topScores.rend());
    if (currentUser->topScores.size() > 10) currentUser->topScores.pop_back();
    saveToFile();
}

int main()
{
    setlocale(LC_ALL, "Russian");
    loadFromFile();

    float fieldWidth = 1280.0f;
    float fieldHeight = 720.0f;
    RenderWindow window(VideoMode(static_cast<unsigned int>(fieldWidth), static_cast<unsigned int>(fieldHeight)), L"Метеоритный налет");

    Font GameFont;
    if (!GameFont.loadFromFile("C:/Windows/Fonts/arial.ttf")) return 1;

    // --- ПЕРЕМЕННЫЕ АВТОРИЗАЦИИ (ОСТАВЛЕН ОДИН ЭКЗЕМПЛЯР) ---
    bool isRegistration = false;
    string inUser = "", inPass = "";
    string statusMsg = "";
    bool typingPass = false;

    // --- ДИЗАЙН ОКНА АВТОРИЗАЦИИ ---
    RectangleShape authBG(Vector2f(400.f, 450.f));
    authBG.setFillColor(Color(30, 30, 30, 230));
    authBG.setOutlineThickness(2);
    authBG.setOutlineColor(Color::Cyan);
    authBG.setPosition(440, 135);

    RectangleShape inputRect(Vector2f(300.f, 40.f));
    inputRect.setFillColor(Color(50, 50, 50));
    inputRect.setOutlineThickness(1);

    Text tLogin, tPass, tTitle, tStatus, tModeSwitch, tHint;
    tTitle.setFont(GameFont); tTitle.setCharacterSize(35); tTitle.setPosition(510, 150);
    tStatus.setFont(GameFont); tStatus.setCharacterSize(18); tStatus.setFillColor(Color::Red); tStatus.setPosition(460, 420);
    tLogin.setFont(GameFont); tLogin.setCharacterSize(20);
    tPass.setFont(GameFont); tPass.setCharacterSize(20);
    tModeSwitch.setFont(GameFont); tModeSwitch.setCharacterSize(16); tModeSwitch.setFillColor(Color::Yellow);
    tModeSwitch.setString(L"Нажми SHIFT+TAB, чтобы сменить режим");
    tModeSwitch.setPosition(475, 540);


    Text uiLoginText, uiPassText, uiHint;
    uiLoginText.setFont(GameFont); uiLoginText.setPosition(500, 300); uiLoginText.setCharacterSize(25);
    uiPassText.setFont(GameFont); uiPassText.setPosition(500, 350); uiPassText.setCharacterSize(25);
    uiHint.setFont(GameFont); uiHint.setPosition(400, 200); uiHint.setString(L"Введите логин и пароль\n(Tab - переключить, Enter - вход)");

    // --- КНОПКИ МЕНЮ ---
    RectangleShape btnPlay(Vector2f(200, 50)), btnShowStats(Vector2f(200, 50)), btnExit(Vector2f(200, 50));
    btnPlay.setPosition(540, 250); btnPlay.setFillColor(Color(0, 150, 0));
    btnShowStats.setPosition(540, 320); btnShowStats.setFillColor(Color(100, 100, 255));
    btnExit.setPosition(540, 390); btnExit.setFillColor(Color(150, 0, 0));

    Text tPlay, tStats, tExit, tStatTitle;
    tPlay.setFont(GameFont); tPlay.setString(L"ИГРАТЬ"); tPlay.setPosition(595, 255);
    tStats.setFont(GameFont); tStats.setString(L"РЕКОРДЫ"); tStats.setPosition(585, 325);
    tExit.setFont(GameFont); tExit.setString(L"ВЫХОД"); tExit.setPosition(600, 395);
    tStatTitle.setFont(GameFont); tStatTitle.setPosition(540, 100); tStatTitle.setCharacterSize(40);

    // --- ИКОНКА И НАСТРОЙКИ ---
    Image icon;
    if (icon.loadFromFile("../image/bobr1.jpg")) window.setIcon(32, 32, icon.getPixelsPtr());
    window.setFramerateLimit(60);

    struct Bullet {
        RectangleShape shape;
        bool active = false;
        float speed = 800.0f;
        Vector2f direction;
        Bullet() {
            shape.setSize(Vector2f(15.f, 8.f));
            shape.setFillColor(Color::Yellow);
            shape.setOutlineColor(Color::White);
            shape.setOutlineThickness(1.f);
        }
    };

    // Панель инструкций (ESC)
    Text textinfo;
    textinfo.setPosition(Vector2f(100.f, 100.f));
    textinfo.setFont(GameFont);
    textinfo.setCharacterSize(30);
    textinfo.setFillColor(Color::White);
    textinfo.setString(L" УПРАВЛЕНИЕ:\n WASD - Движение\n Q - Пауза \n E - Музыка ВКЛ/ВЫКЛ \n R - Купить патроны (50 очков -> 5 шт) \n Space - Стрельба \n ESC - Вернуться в игру");

    const int MAX_BULLETS = 20;
    Bullet bullets[MAX_BULLETS];
    Clock shootClock;
    float shootDelay = 0.2f;

    Texture texEarth;
    if (!texEarth.loadFromFile("../image/earth.png")) return 33;
    RectangleShape Earth(Vector2f(500.f, 500.f));
    Earth.setTexture(&texEarth);
    Earth.setPosition(Vector2f(1100.f, 150.f));

    bool mus = false;
    Music game_music;
    if (!game_music.openFromFile("../music/nyancat.mp3")) return 14;
    game_music.setLoop(true);
    Sound falsound, soundbonM, soundbonB, soundvic;
    SoundBuffer fal, bufM, bufB, vic;
    fal.loadFromFile("../music/faled1.wav"); falsound.setBuffer(fal);
    bufM.loadFromFile("../music/bonusm.wav"); soundbonM.setBuffer(bufM);
    bufB.loadFromFile("../music/bonusB.wav"); soundbonB.setBuffer(bufB);
    vic.loadFromFile("../music/victoria.wav"); soundvic.setBuffer(vic);

    Texture TextureInfoPanel;
    TextureInfoPanel.loadFromFile("../image/newpanel.png");
    RectangleShape GameInfoPanel(Vector2f(489.f, 113.f));
    GameInfoPanel.setTexture(&TextureInfoPanel);
    GameInfoPanel.setPosition(Vector2f(fieldWidth - 489.f, 0.f));

    int Point = 0;
    int pusk = 0;
    double tmpfull = 0;
    int full = 60;

    Text text_full, plusfull, text_pause, end_game, point, pyli;

    // Инициализация текста паузы
    text_pause.setFont(GameFont);
    text_pause.setString(L"ПАУЗА");
    text_pause.setCharacterSize(80);
    text_pause.setFillColor(Color::Red);
    text_pause.setPosition(fieldWidth / 2 - 100, fieldHeight / 2 - 50);

    Texture Progress;
    Progress.loadFromFile("../image/progress.png");
    RectangleShape ProgressBar;
    ProgressBar.setSize(Vector2f(600.f, 20.f));
    ProgressBar.setTexture(&Progress);
    ProgressBar.setPosition(Vector2f((fieldWidth - 600.f) / 2.f, fieldHeight - 30.f));

    int pylik = 20;
    pyli.setFont(GameFont); pyli.setFillColor(Color::Yellow); pyli.setCharacterSize(30);
    pyli.setPosition(fieldWidth - 290.f, 40.f); pyli.setString(L"20");
    Texture TextPyli;
    TextPyli.loadFromFile("../image/Pyla.png");
    RectangleShape Pyli;
    Pyli.setTexture(&TextPyli);
    Pyli.setPosition(fieldWidth - 260.f, 40.f);
    Pyli.setSize(Vector2f(35.f, 35.f));

    Texture NewMenu;
    if (!NewMenu.loadFromFile("../image/MenuSett.jpg")) {};
    RectangleShape Settings;
    Settings.setSize(Vector2f(75.f, 75.f));
    Settings.setTexture(&NewMenu);
    Settings.setPosition(Vector2f(10.f, 10.f));

    Texture MenuSett;
    MenuSett.loadFromFile("../image/MenuSet.png");
    RectangleShape MenuSettings;
    float menuW = 275.f, menuH = 475.f;
    MenuSettings.setSize(Vector2f(menuW, menuH));
    MenuSettings.setTexture(&MenuSett);
    MenuSettings.setPosition(Vector2f((fieldWidth - menuW) / 2.f, (fieldHeight - menuH) / 2.f));

    // Кнопки в меню паузы
    Texture Continue, Exit, MenuTex;
    Continue.loadFromFile("../image/continue.png");
    RectangleShape menuButton1(Vector2f(200.f, 50.f));
    menuButton1.setTexture(&Continue);

    MenuTex.loadFromFile("../image/settings.png");
    RectangleShape menuButton2(Vector2f(200.f, 50.f));
    menuButton2.setTexture(&MenuTex);

    RectangleShape menuButton3(Vector2f(200.f, 50.f));
    menuButton3.setFillColor(Color::Transparent);

    Exit.loadFromFile("../image/Exit.png");
    RectangleShape menuButton4(Vector2f(200.f, 50.f));
    menuButton4.setTexture(&Exit);

    float btnX = (fieldWidth - menuW) / 2.f + (menuW - 200.f) / 2.f;
    float menuY = (fieldHeight - menuH) / 2.f;
    menuButton1.setPosition(Vector2f(btnX, menuY + 105.f));
    menuButton2.setPosition(Vector2f(btnX, menuY + 175.f));
    menuButton3.setPosition(Vector2f(btnX, menuY + 245.f));
    menuButton4.setPosition(Vector2f(btnX, menuY + 315.f));

    bool isSettingsOpen = false;
    RectangleShape SettingsBG(Vector2f(500.f, 400.f));
    SettingsBG.setFillColor(Color(50, 50, 50, 240));
    SettingsBG.setPosition((fieldWidth - 500.f) / 2.f, (fieldHeight - 400.f) / 2.f);

    Text settingsTitle, settingsContent, closeSettingsText;
    settingsTitle.setFont(GameFont); settingsTitle.setString(L"НАСТРОЙКИ"); settingsTitle.setCharacterSize(40);
    settingsTitle.setPosition(SettingsBG.getPosition().x + 130.f, SettingsBG.getPosition().y + 20.f);
    settingsContent.setFont(GameFont); settingsContent.setCharacterSize(20);
    settingsContent.setPosition(SettingsBG.getPosition().x + 50.f, SettingsBG.getPosition().y + 100.f);
    RectangleShape closeSettingsBtn(Vector2f(200.f, 40.f));
    closeSettingsBtn.setFillColor(Color(150, 0, 0));
    closeSettingsBtn.setPosition(SettingsBG.getPosition().x + 150.f, SettingsBG.getPosition().y + 330.f);
    closeSettingsText.setFont(GameFont); closeSettingsText.setString(L"ЗАКРЫТЬ"); closeSettingsText.setCharacterSize(20);
    closeSettingsText.setPosition(closeSettingsBtn.getPosition().x + 50.f, closeSettingsBtn.getPosition().y + 7.f);

    point.setFont(GameFont); point.setFillColor(Color::Green); point.setCharacterSize(30);
    point.setPosition(fieldWidth - 180.f, 37.f); point.setString(L"0 очков");

    text_full.setFont(GameFont); text_full.setFillColor(Color::Green); text_full.setCharacterSize(30);
    text_full.setPosition(fieldWidth - 440.f, 40.f); text_full.setString("100Тонн");

    plusfull.setFont(GameFont); plusfull.setFillColor(Color::Green); plusfull.setCharacterSize(25);

    Texture TextureBackground;
    TextureBackground.loadFromFile("../image/space3.jpg");
    TextureBackground.setRepeated(true);

    RectangleShape gamingbackground(Vector2f(fieldWidth, fieldHeight));
    gamingbackground.setTexture(&TextureBackground);
    gamingbackground.setTextureRect(IntRect(0, 0, (int)fieldWidth, (int)fieldHeight));

    RectangleShape gamingbackground2(Vector2f(fieldWidth, fieldHeight));
    gamingbackground2.setTexture(&TextureBackground);
    gamingbackground2.setTextureRect(IntRect(0, 0, (int)fieldWidth, (int)fieldHeight));
    gamingbackground2.setPosition(Vector2f(fieldWidth, 0.f));

    Texture TextureToplivo;
    TextureToplivo.loadFromFile("../image/fulltoplivo.png");
    RectangleShape Toplivo;
    Toplivo.setSize(Vector2f(35.f, 35.f));
    Toplivo.setTexture(&TextureToplivo);
    Toplivo.setPosition(Vector2f(fieldWidth - 390.f, 40.f));

    bool GameOver = false, GamePause = false;
    bool victory = false;
    bool GameState = false; // Состояние показа управления (ESC)
    bool MenuSet = false;   // Состояние меню настроек

    Vector2f pos_bg;
    Clock clock, clockAnim, clockAnimMeteor, clockAnimText, victoryClock, fuelclock;
    float timeDelta, TimePlayer, TimeGamingBackGround, timeMeteor;

    Vector2f moveRec(0.f, 0.f);
    Texture TexPlayer;
    TexPlayer.loadFromFile("../image/nyancat.png");
    RectangleShape player(Vector2f(50.f, 30.f));
    player.setTexture(&TexPlayer);
    player.setPosition(Vector2f(80.f, fieldHeight / 2.f));

    int arrAnim[3]{ 2, 37, 67 };
    int Frame = 2, stepanim = -1;
    Texture herotexture;
    herotexture.loadFromFile("../image/sprayrain.png");
    Sprite herosprite;
    herosprite.setTexture(herotexture);
    herosprite.setTextureRect(IntRect(0, 100, 100, 31));

    FrameAnim DestructAnim;
    DestructAnim.Frame = 5; DestructAnim.Frame1 = 15; DestructAnim.Step = 100; DestructAnim.Step1 = 100;
    Texture texdest;
    texdest.loadFromFile("../image/boom1.png");
    Sprite destruction;
    destruction.setTexture(texdest);
    destruction.setTextureRect(IntRect(5, 15, 95, 80));
    destruction.scale(0.7f, 0.7f);

    meteor Meteor[20];
    int nMeteor = 20;
    for (int i = 0; i < nMeteor; i++) Meteor[i].restart(fieldWidth, fieldHeight);

    CircleShape Rcircle(5.f);
    Rcircle.setFillColor(Color::Red);
    Rcircle.setOutlineThickness(2.f);
    Rcircle.setOutlineColor(Color(255, 155, 0));
    Rcircle.setPosition(ProgressBar.getPosition().x + 10.f, fieldHeight - 25.f);

    Full Canister("../image/zapravka.png", 320, 320);

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (currentAppState == LOGIN_SCREEN) {
                if (event.type == Event::TextEntered) {
                    if (event.text.unicode == 13) { // Enter
                        if (inUser.empty() || inPass.empty()) {
                            statusMsg = "Заполните все поля!";
                        }
                        else {
                            bool found = false;
                            for (auto& u : allUsers) {
                                if (u.username == inUser) {
                                    if (!isRegistration) { // Логика ВХОДА
                                        if (u.password == inPass) {
                                            currentUser = &u; found = true;
                                            currentAppState = MAIN_MENU_SCREEN;
                                        }
                                        else statusMsg = "Неверный пароль!";
                                    }
                                    else { // Логика РЕГИСТРАЦИИ (логин занят)
                                        statusMsg = "Этот логин уже занят!";
                                        found = true;
                                    }
                                    break;
                                }
                            }

                            if (!found && isRegistration) { // Успешная регистрация
                                User newUser; newUser.username = inUser; newUser.password = inPass;
                                allUsers.push_back(newUser);
                                currentUser = &allUsers.back();
                                saveToFile();
                                currentAppState = MAIN_MENU_SCREEN;
                            }
                            else if (!found && !isRegistration) {
                                statusMsg = "Пользователь не найден!";
                            }
                        }
                    }
                    else if (event.text.unicode == 9) { // TAB - смена поля или режима
                        typingPass = !typingPass;
                    }
                    else if (event.text.unicode == 8) { // Backspace
                        if (typingPass) { if (!inPass.empty()) inPass.pop_back(); }
                        else { if (!inUser.empty()) inUser.pop_back(); }
                    }
                    else if (event.text.unicode < 128 && event.text.unicode > 32) {
                        if (typingPass) inPass += (char)event.text.unicode;
                        else inUser += (char)event.text.unicode;
                    }
                }

                if (event.type == Event::KeyPressed && event.key.code == Keyboard::Tab) {
                    if (Keyboard::isKeyPressed(Keyboard::LShift)) {
                        isRegistration = !isRegistration;
                        statusMsg = "";
                    }
                }
            }
            if (currentAppState == LOGIN_SCREEN) {
                if (event.type == Event::TextEntered) {
                    if (event.text.unicode == 13) typingPass = true;
                    else if (event.text.unicode == 9) typingPass = !typingPass;
                    else if (event.text.unicode == 8) {
                        if (typingPass) { if (!inPass.empty()) inPass.pop_back(); }
                        else { if (!inUser.empty()) inUser.pop_back(); }
                    }
                    else if (event.text.unicode < 128) {
                        if (typingPass) inPass += (char)event.text.unicode;
                        else inUser += (char)event.text.unicode;
                    }
                }
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::Enter && !inUser.empty() && !inPass.empty()) {
                    bool found = false;
                    for (auto& u : allUsers) {
                        if (u.username == inUser && u.password == inPass) {
                            currentUser = &u; found = true; break;
                        }
                    }
                    if (!found) {
                        User newUser; newUser.username = inUser; newUser.password = inPass;
                        allUsers.push_back(newUser); currentUser = &allUsers.back();
                        saveToFile();
                    }
                    currentAppState = MAIN_MENU_SCREEN;
                }
            }
            else if (currentAppState == MAIN_MENU_SCREEN) {
                if (event.type == Event::MouseButtonPressed && event.mouseButton.button == Mouse::Left) {
                    Vector2f m = window.mapPixelToCoords(Mouse::getPosition(window));
                    if (btnPlay.getGlobalBounds().contains(m)) currentAppState = GAME_SCREEN;
                    if (btnShowStats.getGlobalBounds().contains(m)) currentAppState = STATS_SCREEN;
                    if (btnExit.getGlobalBounds().contains(m)) window.close();
                }
            }
            else if (currentAppState == STATS_SCREEN) {
                if (event.type == Event::KeyPressed || event.type == Event::MouseButtonPressed) currentAppState = MAIN_MENU_SCREEN;
            }
            else if (currentAppState == GAME_SCREEN) {
                if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                    sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
                    if (isSettingsOpen) { if (closeSettingsBtn.getGlobalBounds().contains(mousePos)) isSettingsOpen = false; }
                    else if (MenuSet) {
                        if (menuButton1.getGlobalBounds().contains(mousePos)) { MenuSet = false; GamePause = false; }
                        if (menuButton2.getGlobalBounds().contains(mousePos)) isSettingsOpen = true;
                        if (menuButton4.getGlobalBounds().contains(mousePos)) window.close();
                    }
                    else if (Settings.getGlobalBounds().contains(mousePos)) { MenuSet = !MenuSet; GamePause = !GamePause; }
                }
                if (event.type == Event::KeyPressed)
                {
                    if (event.key.code == Keyboard::R && Point >= 50) { pylik += 5; Point -= 50; pyli.setString(to_string(pylik)); }
                    if (event.key.code == Keyboard::Q) { GamePause = !GamePause; }
                    if (event.key.code == Keyboard::Escape) GameState = !GameState; // Показать/скрыть инструкцию
                    if (event.key.code == Keyboard::E) { mus = !mus; if (mus) game_music.play(); else game_music.stop(); }

                    if (event.key.code == Keyboard::Space && !GameOver && !victory && !GamePause && !GameState && full > 0 && pylik > 0)
                    {
                        if (shootClock.getElapsedTime().asSeconds() >= shootDelay) {
                            pylik--; pyli.setString(to_string(pylik)); shootClock.restart();
                            for (int i = 0; i < MAX_BULLETS; i++) {
                                if (!bullets[i].active) {
                                    bullets[i].active = true;
                                    bullets[i].shape.setPosition(player.getPosition().x + 50.f, player.getPosition().y + 11.f);
                                    bullets[i].direction = Vector2f(1.f, 0.f); break;
                                }
                            }
                        }
                    }
                    if (!victory && !GameOver && !GamePause && !GameState) {
                        if (event.key.code == Keyboard::S) moveRec.y = 0.5f * TimePlayer;
                        if (event.key.code == Keyboard::W) moveRec.y = -0.5f * TimePlayer;
                        if (event.key.code == Keyboard::A) moveRec.x = -0.5f * TimePlayer;
                        if (event.key.code == Keyboard::D) moveRec.x = 0.5f * TimePlayer;
                    }
                }
                else if (event.type == Event::KeyReleased)
                {
                    if (event.key.code == Keyboard::S || event.key.code == Keyboard::W) moveRec.y = 0;
                    if (event.key.code == Keyboard::A || event.key.code == Keyboard::D) moveRec.x = 0;
                }
            }
            if (event.type == sf::Event::Closed) window.close();
        }

        // --- ЛОГИКА ОБНОВЛЕНИЯ ---
        if (currentAppState == GAME_SCREEN) {
            timeDelta = (float)clock.getElapsedTime().asMicroseconds();
            TimeGamingBackGround = timeDelta / 6000.f;
            TimePlayer = timeDelta / 2000.f;
            timeMeteor = timeDelta / 3000.f;
            clock.restart();

            if (!GamePause && !victory && !GameOver && !GameState) {
                if (fuelclock.getElapsedTime().asSeconds() >= 0.35f) { if (full > 0) full--; fuelclock.restart(); }

                // Пули
                for (int i = 0; i < MAX_BULLETS; i++) {
                    if (bullets[i].active) {
                        bullets[i].shape.move(bullets[i].direction * bullets[i].speed * (timeDelta / 1000000.0f));
                        for (int j = 0; j < nMeteor; j++) {
                            if (bullets[i].shape.getGlobalBounds().intersects(Meteor[j].getMeteorBounds())) {
                                bullets[i].active = false; Meteor[j].restart(fieldWidth, fieldHeight); Point += 10 + rand() % 10; break;
                            }
                        }
                        if (bullets[i].shape.getPosition().x > fieldWidth) bullets[i].active = false;
                    }
                }

                // Движение и анимация
                playermove(player, moveRec, fieldWidth, fieldHeight);
                if (clockAnim.getElapsedTime() > milliseconds(100)) {
                    clockAnim.restart(); Frame += stepanim; herosprite.setTextureRect(IntRect(0, arrAnim[Frame], 100, 28));
                    if (Frame == 0) stepanim = 1; if (Frame == 2) stepanim = -1;
                }
                if (clockAnimMeteor.getElapsedTime() > microseconds(80)) {
                    clockAnimMeteor.restart(); for (int i = 0; i < nMeteor; i++) Meteor[i].animathion(); Rcircle.move(0.08f, 0);
                }

                herosprite.setPosition(player.getPosition().x - 83.f, player.getPosition().y - 2.f);
                gamingbackground.move(-0.2f * TimeGamingBackGround, 0); if (gamingbackground.getPosition().x <= -fieldWidth) gamingbackground.setPosition(fieldWidth, 0);
                gamingbackground2.move(-0.2f * TimeGamingBackGround, 0); if (gamingbackground2.getPosition().x <= -fieldWidth) gamingbackground2.setPosition(fieldWidth, 0);

                for (int i = 0; i < nMeteor; i++) {
                    Meteor[i].move(timeMeteor);
                    if (Meteor[i].colllision(player.getGlobalBounds())) { falsound.play(); GameOver = true; destruction.setPosition(player.getPosition()); break; }
                }

                Canister.move(timeMeteor);
                if (Canister.colllision(player.getGlobalBounds())) {
                    tmpfull = 10 + rand() % 30; full += (int)tmpfull;
                    if (tmpfull > 50) soundbonB.play(); else soundbonM.play();
                    plusfull.setString("+" + to_string((int)tmpfull));
                    plusfull.setPosition(player.getPosition().x, player.getPosition().y - 20);
                    pusk = 40; Canister.restart();
                }

                if (pusk > 0 && clockAnimText.getElapsedTime() > milliseconds(50)) { clockAnimText.restart(); pusk--; plusfull.move(0, -1); }

                if (Rcircle.getPosition().x > (ProgressBar.getPosition().x + ProgressBar.getSize().x - 10)) {
                    victory = true; game_music.stop(); soundvic.play(); victoryClock.restart(); updatePlayerScore(Point);
                }
            }

            if (GameOver) {
                if (clockAnimMeteor.getElapsedTime() > milliseconds(80)) {
                    clockAnimMeteor.restart(); DestructAnim.Frame += DestructAnim.Step;
                    if (DestructAnim.Frame > 405) { DestructAnim.Frame1 += DestructAnim.Step1; DestructAnim.Frame = 5; }
                    if (DestructAnim.Frame1 > 415) {
                        updatePlayerScore(Point); GameOver = false; player.setPosition(80.f, fieldHeight / 2.f);
                        for (int i = 0; i < nMeteor; i++) Meteor[i].restart(fieldWidth, fieldHeight);
                        Canister.restart(); Rcircle.setPosition(ProgressBar.getPosition().x + 10.f, fieldHeight - 25.f);
                        DestructAnim.Frame = 5; DestructAnim.Frame1 = 15; full = 60; Point = 0; pylik = 20;
                        currentAppState = MAIN_MENU_SCREEN;
                    }
                    else destruction.setTextureRect(IntRect(DestructAnim.Frame, DestructAnim.Frame1, 95, 80));
                }
            }
            if (victory && victoryClock.getElapsedTime() > seconds(3)) currentAppState = MAIN_MENU_SCREEN;

            point.setString(to_string(Point) + L" Очков"); text_full.setString(to_string(full));
            pyli.setString(to_string(pylik));
        }

        // --- ОТРИСОВКА ---
        window.clear();

        // --- ЭКРАН ЛОГИНА / РЕГИСТРАЦИИ ---
        if (currentAppState == LOGIN_SCREEN) {
            window.draw(gamingbackground);
            window.draw(authBG);

            // Заголовок: Вход или Регистрация
            tTitle.setString(isRegistration ? L"РЕГИСТРАЦИЯ" : L"ВХОД");
            window.draw(tTitle);

            // Сообщение об ошибках (красным)
            // Чтобы не было ошибки C2679, используем sf::String для вывода русского из std::string
            tStatus.setString(sf::String::fromUtf8(statusMsg.begin(), statusMsg.end()));
            window.draw(tStatus);

            // Поле логина (рамка + текст)
            inputRect.setPosition(490, 260);
            inputRect.setOutlineColor(!typingPass ? Color::Cyan : Color::White);
            window.draw(inputRect);

            tLogin.setString(L"Логин: " + sf::String::fromUtf8(inUser.begin(), inUser.end()));
            tLogin.setPosition(500, 265);
            window.draw(tLogin);

            // Поле пароля (рамка + звездочки)
            inputRect.setPosition(490, 340);
            inputRect.setOutlineColor(typingPass ? Color::Cyan : Color::White);
            window.draw(inputRect);

            string stars(inPass.length(), '*');
            tPass.setString(L"Пароль: " + stars);
            tPass.setPosition(500, 345);
            window.draw(tPass);

            // Подсказки внизу
            tHint.setString(L"Enter - подтвердить, Tab - поле, Shift+Tab - режим");
            tHint.setPosition(470, 480);
            window.draw(tHint);
            window.draw(tModeSwitch);
        }

        // --- ГЛАВНОЕ МЕНЮ ---
        else if (currentAppState == MAIN_MENU_SCREEN) {
            window.draw(gamingbackground); // Рисуем фон и в меню
            window.draw(btnPlay); window.draw(tPlay);
            window.draw(btnShowStats); window.draw(tStats);
            window.draw(btnExit); window.draw(tExit);
        }

        // --- ЭКРАН СТАТИСТИКИ ---
        else if (currentAppState == STATS_SCREEN) {
            window.draw(gamingbackground);
            if (currentUser) {
                sf::String sText = L"Лучшие результаты " + sf::String::fromUtf8(currentUser->username.begin(), currentUser->username.end()) + L":\n\n";
                for (size_t i = 0; i < currentUser->topScores.size(); i++) {
                    sText += to_string(i + 1) + ". " + to_string(currentUser->topScores[i]) + "\n";
                }
                tStatTitle.setString(sText + L"\n(Любая клавиша - назад)");
                window.draw(tStatTitle);
            }
        }

        // --- ИГРОВОЙ ПРОЦЕСС ---
        else if (currentAppState == GAME_SCREEN) {
            window.draw(gamingbackground);
            window.draw(gamingbackground2);

            if (GameState) {
                window.draw(textinfo);
            }
            else {
                if (victory) {
                    window.draw(Earth);
                }
                else {
                    window.draw(player);
                    window.draw(herosprite);

                    if (GameOver) {
                        window.draw(destruction);
                    }
                    else {
                        for (int i = 0; i < nMeteor; i++) Meteor[i].draw(window);
                        Canister.draw(window);
                        if (pusk > 0) window.draw(plusfull);
                    }

                    for (int i = 0; i < MAX_BULLETS; i++) {
                        if (bullets[i].active) window.draw(bullets[i].shape);
                    }

                    window.draw(Settings);
                    window.draw(GameInfoPanel);
                    window.draw(ProgressBar);
                    window.draw(pyli);
                    window.draw(Pyli);
                    window.draw(Rcircle);
                    window.draw(point);
                    window.draw(text_full);
                    window.draw(Toplivo);

                    if (GamePause && !MenuSet) window.draw(text_pause);
                }

                if (MenuSet) {
                    window.draw(MenuSettings);
                    window.draw(menuButton1);
                    window.draw(menuButton2);
                    window.draw(menuButton3);
                    window.draw(menuButton4);
                }

                if (isSettingsOpen) {
                    settingsContent.setString(L"МУЗЫКА (E): " + sf::String(mus ? L"ВКЛ" : L"ВЫКЛ") + L"\nОЧКОВ: " + to_string(Point));
                    window.draw(SettingsBG);
                    window.draw(settingsTitle);
                    window.draw(settingsContent);
                    window.draw(closeSettingsBtn);
                    window.draw(closeSettingsText);
                }
            }
        }

        window.display();
    }
    return 0;
}
