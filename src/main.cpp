#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <vector>
#include <string>
#include <algorithm>
#include "Player.h"
#include "Platform.h"
#include "Enemy.h"
#include "Rickshaw.h"
#include "StrayDog.h"
#include "Coin.h"

// 1 square = 50px, ground at y=650
static float gX(float col)          { return col * 50.f; }
static float gY(float rows)         { return 650.f - rows * 50.f; }
static const float GCY = 618.f;     // ground coin y

std::string getLevelName(int l) {
    switch(l){ case 1:return"Saddar"; case 2:return"Clifton";
               case 3:return"Korangi"; case 4:return"Lyari";
               case 5:return"Sea View"; default:return""; }
}
std::string getBgFile(int l) {
    switch(l){
        case 1: return "/Users/alihumayun/MarioGame/assets/bg_saddar.png";
        case 2: return "/Users/alihumayun/MarioGame/assets/bg_clifton.png";
        case 3: return "/Users/alihumayun/MarioGame/assets/bg_korangi.png";
        case 4: return "/Users/alihumayun/MarioGame/assets/bg_lyari.png";
        case 5: return "/Users/alihumayun/MarioGame/assets/bg_seaview.png";
        default: return "/Users/alihumayun/MarioGame/assets/bg_saddar.png";
    }
}
std::string getLevelClearText(int l) {
    switch(l){
        case 1: return "Saddar secured!\nThe trail leads to Clifton...";
        case 2: return "Clifton cleared!\nHe has been moved deeper\ninto the city...";
        case 3: return "Korangi done!\nThe rickshaws are getting faster.\nStay sharp.";
        case 4: return "Lyari survived!\nSea View is next. Final stretch.";
        default: return "";
    }
}
void scaleToScreen(sf::Sprite& spr, const sf::Texture& tex) {
    sf::Vector2u ts = tex.getSize();
    if (ts.x > 0 && ts.y > 0)
        spr.setScale(sf::Vector2f(1280.f/ts.x, 720.f/ts.y));
}

struct GroundSegment { float x, width; };
struct LevelData {
    std::vector<Platform>      platforms;
    std::vector<Enemy*>        enemies;
    std::vector<Coin>          coins;
    std::vector<GroundSegment> ground;
    float                      goalX;
    std::string                trenchName;
};
void clearLevel(LevelData& ld) {
    for (auto e : ld.enemies) delete e;
    ld.enemies.clear(); ld.platforms.clear();
    ld.coins.clear();   ld.ground.clear();
}

// Enemy helpers
Enemy* rOnP(float px, float pw, float py) {
    auto* e = new Rickshaw(px+10.f, py-42.f);
    e->setPatrol(px+10.f, pw-70.f);
    e->setGroundClamp(py);
    return e;
}
Enemy* dOnP(float px, float pw, float py) {
    auto* e = new StrayDog(px+10.f, py-37.f);
    e->setPatrol(px+10.f, pw-55.f);
    e->setGroundClamp(py);
    return e;
}
Enemy* rGnd(float x, float gy=650.f) {
    auto* e = new Rickshaw(x, gy-42.f);
    e->setGroundClamp(gy);
    return e;
}
Enemy* dGnd(float x, float gy=650.f) {
    auto* e = new StrayDog(x, gy-37.f);
    e->setGroundClamp(gy);
    return e;
}

LevelData buildLevel(int level) {
    LevelData ld;
    ld.trenchName = "";
    const float pw1=225.f, pw2=200.f, pw3=175.f;

    if (level == 1) {
        // SADDAR — 57 sq, no trench
        ld.ground.push_back({0.f, 5000.f});
        ld.goalX = gX(54.f);

        // LEFT HALF (col 0-36)
        float p1y=gY(3);
        ld.platforms.push_back(Platform(gX(3), p1y, pw1, 25.f));
        ld.coins.push_back(Coin(gX(4),p1y-30)); ld.coins.push_back(Coin(gX(5),p1y-30)); ld.coins.push_back(Coin(gX(6),p1y-30));

        ld.enemies.push_back(rGnd(gX(11)));

        float p2y=gY(5);
        ld.platforms.push_back(Platform(gX(10), p2y, pw1, 25.f));
        ld.enemies.push_back(rOnP(gX(10), pw1, p2y));
        ld.coins.push_back(Coin(gX(11), p2y-30));

        ld.coins.push_back(Coin(gX(16), GCY));

        float p3y=gY(7);
        ld.platforms.push_back(Platform(gX(16), p3y, pw1, 25.f));
        ld.enemies.push_back(rOnP(gX(16), pw1, p3y));
        ld.coins.push_back(Coin(gX(17),p3y-30)); ld.coins.push_back(Coin(gX(18),p3y-30)); ld.coins.push_back(Coin(gX(19),p3y-30));

        float p4y=gY(5);
        ld.platforms.push_back(Platform(gX(22), p4y, pw1, 25.f));
        ld.enemies.push_back(rOnP(gX(22), pw1, p4y));
        ld.coins.push_back(Coin(gX(23), p4y-30));

        float p5y=gY(7);
        ld.platforms.push_back(Platform(gX(29), p5y, pw1, 25.f));
        ld.coins.push_back(Coin(gX(30),p5y-30)); ld.coins.push_back(Coin(gX(31),p5y-30)); ld.coins.push_back(Coin(gX(32),p5y-30));

        // RIGHT HALF (col 33-57, 3-col overlap)
        float p6y=gY(3);
        ld.platforms.push_back(Platform(gX(33), p6y, pw1, 25.f));
        ld.coins.push_back(Coin(gX(34), p6y-30));

        ld.enemies.push_back(rGnd(gX(40)));

        float p7y=gY(5);
        ld.platforms.push_back(Platform(gX(39), p7y, pw1, 25.f));
        ld.enemies.push_back(rOnP(gX(39), pw1, p7y));
        ld.coins.push_back(Coin(gX(40), p7y-30));

        float p8y=gY(7);
        ld.platforms.push_back(Platform(gX(45), p8y, pw1, 25.f));
        ld.coins.push_back(Coin(gX(45),p8y-30)); ld.coins.push_back(Coin(gX(46),p8y-30)); ld.coins.push_back(Coin(gX(47),p8y-30));

        ld.coins.push_back(Coin(gX(43),GCY)); ld.coins.push_back(Coin(gX(50),GCY));
    }
    else if (level == 2) {
        // CLIFTON — 60 sq, Gujjar Nala cols 20-26
        ld.trenchName = "Gujjar Nala!";
        ld.ground.push_back({0.f,    gX(20)});
        ld.ground.push_back({gX(26), 5000.f});
        ld.goalX = gX(57.f);

        // LEFT HALF
        float p1y=gY(2);
        ld.platforms.push_back(Platform(gX(0), p1y, pw2, 25.f));
        ld.coins.push_back(Coin(gX(0),GCY)); ld.coins.push_back(Coin(gX(1),GCY)); ld.coins.push_back(Coin(gX(2),GCY));

        ld.enemies.push_back(dGnd(gX(5)));

        float p2y=gY(4);
        ld.platforms.push_back(Platform(gX(8), p2y, pw2, 25.f));
        ld.enemies.push_back(rOnP(gX(8), pw2, p2y));
        ld.coins.push_back(Coin(gX(9), p2y-30));

        float p3y=gY(6);
        ld.platforms.push_back(Platform(gX(13), p3y, pw2, 25.f));
        ld.coins.push_back(Coin(gX(13),p3y-30)); ld.coins.push_back(Coin(gX(14),p3y-30)); ld.coins.push_back(Coin(gX(15),p3y-30));

        ld.enemies.push_back(dGnd(gX(11)));

        float p4y=gY(4);
        ld.platforms.push_back(Platform(gX(17), p4y, pw2, 25.f));
        ld.coins.push_back(Coin(gX(17),p4y-30)); ld.coins.push_back(Coin(gX(18),p4y-30)); ld.coins.push_back(Coin(gX(19),p4y-30));

        // Bridge over nala
        ld.platforms.push_back(Platform(gX(21), gY(2), pw2, 25.f));

        ld.coins.push_back(Coin(gX(11),GCY)); ld.coins.push_back(Coin(gX(15),GCY)); ld.coins.push_back(Coin(gX(19),GCY));

        // RIGHT HALF
        float p5y=gY(4);
        ld.platforms.push_back(Platform(gX(27), p5y, pw2, 25.f));
        ld.enemies.push_back(rOnP(gX(27), pw2, p5y));
        ld.coins.push_back(Coin(gX(27),p5y-30)); ld.coins.push_back(Coin(gX(28),p5y-30)); ld.coins.push_back(Coin(gX(29),p5y-30));

        ld.enemies.push_back(dGnd(gX(32)));

        float p6y=gY(6);
        ld.platforms.push_back(Platform(gX(33), p6y, pw2, 25.f));
        ld.enemies.push_back(dOnP(gX(33), pw2, p6y));
        ld.coins.push_back(Coin(gX(33),p6y-30)); ld.coins.push_back(Coin(gX(34),p6y-30)); ld.coins.push_back(Coin(gX(35),p6y-30));

        float p7y=gY(4);
        ld.platforms.push_back(Platform(gX(39), p7y, pw2, 25.f));
        ld.enemies.push_back(rOnP(gX(39), pw2, p7y));
        ld.coins.push_back(Coin(gX(40), p7y-30));

        float p8y=gY(6);
        ld.platforms.push_back(Platform(gX(45), p8y, pw2, 25.f));
        ld.enemies.push_back(dOnP(gX(45), pw2, p8y));

        ld.coins.push_back(Coin(gX(44),GCY)); ld.coins.push_back(Coin(gX(50),GCY));
        ld.coins.push_back(Coin(gX(52),GCY)); ld.coins.push_back(Coin(gX(54),GCY));
        ld.enemies.push_back(rGnd(gX(50)));
    }
    else if (level == 3) {
        // KORANGI — 63 sq, 2 nalas: cols 15-18 and 55-58
        ld.trenchName = "Korangi Nala!";
        ld.ground.push_back({0.f,    gX(15)});
        ld.ground.push_back({gX(18), gX(55)-gX(18)});
        ld.ground.push_back({gX(58), 5000.f});
        ld.goalX = gX(61.f);

        // LEFT HALF
        float p1y=gY(7);
        ld.platforms.push_back(Platform(gX(0), p1y, pw3, 25.f));
        ld.enemies.push_back(rOnP(gX(0), pw3, p1y));

        float p2y=gY(5);
        ld.platforms.push_back(Platform(gX(3), p2y, pw3, 25.f));
        ld.coins.push_back(Coin(gX(3),p2y-30)); ld.coins.push_back(Coin(gX(4),p2y-30)); ld.coins.push_back(Coin(gX(5),p2y-30));

        ld.enemies.push_back(dGnd(gX(1)));
        ld.coins.push_back(Coin(gX(5), GCY));

        float p3y=gY(6);
        ld.platforms.push_back(Platform(gX(8), p3y, pw3, 25.f));
        ld.enemies.push_back(rOnP(gX(8), pw3, p3y));

        float p4y=gY(3);
        ld.platforms.push_back(Platform(gX(8), p4y, pw3, 25.f));
        ld.enemies.push_back(dOnP(gX(8), pw3, p4y));

        float p5y=gY(8);
        ld.platforms.push_back(Platform(gX(12), p5y, pw3, 25.f));
        ld.enemies.push_back(rOnP(gX(12), pw3, p5y));

        ld.coins.push_back(Coin(gX(18),GCY)); ld.coins.push_back(Coin(gX(20),GCY)); ld.coins.push_back(Coin(gX(21),GCY));

        float p6y=gY(5);
        ld.platforms.push_back(Platform(gX(18), p6y, pw3, 25.f));
        ld.coins.push_back(Coin(gX(18),p6y-30)); ld.coins.push_back(Coin(gX(19),p6y-30)); ld.coins.push_back(Coin(gX(20),p6y-30));

        float p7y=gY(6);
        ld.platforms.push_back(Platform(gX(22), p7y, pw3, 25.f));
        ld.enemies.push_back(rOnP(gX(22), pw3, p7y));

        float p8y=gY(4);
        ld.platforms.push_back(Platform(gX(26), p8y, pw3, 25.f));
        ld.enemies.push_back(dOnP(gX(26), pw3, p8y));

        ld.enemies.push_back(rGnd(gX(34)));

        // RIGHT HALF
        float p9y=gY(5);
        ld.platforms.push_back(Platform(gX(36), p9y, pw3, 25.f));
        ld.coins.push_back(Coin(gX(36),p9y-30)); ld.coins.push_back(Coin(gX(37),p9y-30)); ld.coins.push_back(Coin(gX(38),p9y-30));

        float p10y=gY(7);
        ld.platforms.push_back(Platform(gX(42), p10y, pw3, 25.f));
        ld.enemies.push_back(dOnP(gX(42), pw3, p10y));

        ld.enemies.push_back(rGnd(gX(33)));
        ld.enemies.push_back(dGnd(gX(43)));
        ld.coins.push_back(Coin(gX(38),GCY)); ld.coins.push_back(Coin(gX(39),GCY));
        ld.coins.push_back(Coin(gX(43),GCY)); ld.coins.push_back(Coin(gX(44),GCY)); ld.coins.push_back(Coin(gX(45),GCY));
    }
    else if (level == 4) {
        // LYARI — 66 sq, 2 Lyari Rivers: cols 10-32 and 40-59
        ld.trenchName = "Lyari River!";
        ld.ground.push_back({0.f,    gX(10)});
        ld.ground.push_back({gX(32), gX(40)-gX(32)});
        ld.ground.push_back({gX(59), 5000.f});
        ld.goalX = gX(64.f);

        // LEFT HALF
        float p1y=gY(2);
        ld.platforms.push_back(Platform(gX(0), p1y, pw3, 25.f));
        ld.enemies.push_back(rOnP(gX(0), pw3, p1y));
        ld.coins.push_back(Coin(gX(2),p1y-30)); ld.coins.push_back(Coin(gX(3),p1y-30)); ld.coins.push_back(Coin(gX(4),p1y-30));

        ld.enemies.push_back(dGnd(gX(1)));

        float p2y=gY(4);
        ld.platforms.push_back(Platform(gX(7), p2y, pw3, 25.f));
        ld.enemies.push_back(dOnP(gX(7), pw3, p2y));
        ld.coins.push_back(Coin(gX(7),p2y-30)); ld.coins.push_back(Coin(gX(9),p2y-30));

        float p3y=gY(2);
        ld.platforms.push_back(Platform(gX(11), p3y, pw3, 25.f));
        ld.enemies.push_back(rOnP(gX(11), pw3, p3y));

        float p4y=gY(4);
        ld.platforms.push_back(Platform(gX(15), p4y, pw3, 25.f));
        ld.enemies.push_back(rOnP(gX(15), pw3, p4y));
        ld.coins.push_back(Coin(gX(15), p4y-30));

        float p5y=gY(2);
        ld.platforms.push_back(Platform(gX(18), p5y, pw3, 25.f));
        ld.enemies.push_back(dOnP(gX(18), pw3, p5y));

        float p6y=gY(5);
        ld.platforms.push_back(Platform(gX(22), p6y, pw3, 25.f));
        ld.enemies.push_back(rOnP(gX(22), pw3, p6y));
        ld.coins.push_back(Coin(gX(22), p6y-30));

        float p7y=gY(2);
        ld.platforms.push_back(Platform(gX(26), p7y, pw3, 25.f));
        ld.enemies.push_back(dOnP(gX(26), pw3, p7y));

        ld.enemies.push_back(dGnd(gX(35)));

        // RIGHT HALF
        float p8y=gY(5);
        ld.platforms.push_back(Platform(gX(36), p8y, pw3, 25.f));
        ld.coins.push_back(Coin(gX(36),p8y-30)); ld.coins.push_back(Coin(gX(37),p8y-30)); ld.coins.push_back(Coin(gX(38),p8y-30));

        float p9y=gY(3);
        ld.platforms.push_back(Platform(gX(40), p9y, pw3, 25.f));
        ld.enemies.push_back(rOnP(gX(40), pw3, p9y));
        ld.coins.push_back(Coin(gX(40),p9y-30)); ld.coins.push_back(Coin(gX(42),p9y-30)); ld.coins.push_back(Coin(gX(43),p9y-30));

        float p10y=gY(5);
        ld.platforms.push_back(Platform(gX(44), p10y, pw3, 25.f));
        ld.enemies.push_back(dOnP(gX(44), pw3, p10y));

        float p11y=gY(3);
        ld.platforms.push_back(Platform(gX(48), p11y, pw3, 25.f));
        ld.enemies.push_back(rOnP(gX(48), pw3, p11y));
        ld.platforms.push_back(Platform(gX(51.5), p11y, pw3 , 25.f));
        ld.coins.push_back(Coin(gX(59),GCY)); ld.coins.push_back(Coin(gX(60),GCY)); ld.coins.push_back(Coin(gX(61),GCY));
        ld.enemies.push_back(dGnd(gX(60)));
    }
    else if (level == 5) {
        // SEA VIEW — 69 sq, multiple water sections
        ld.trenchName = "Sea View Waves!";
        ld.ground.push_back({0.f,    gX(21)});
        ld.ground.push_back({gX(36), gX(3)});
        ld.ground.push_back({gX(50), gX(4)});
        ld.ground.push_back({gX(58), gX(4)});
        ld.ground.push_back({gX(66), 5000.f});
        ld.goalX = gX(67.f);

        // LEFT HALF
        float p1y=gY(2);
        ld.platforms.push_back(Platform(gX(0), p1y, pw3, 25.f));
        ld.enemies.push_back(rOnP(gX(0), pw3 * 2.f, p1y));

        float p2y=gY(6);
        ld.platforms.push_back(Platform(gX(3), p2y, pw3, 25.f));
        ld.enemies.push_back(rOnP(gX(3), pw3, p2y));

        float p3y=gY(2);
        ld.platforms.push_back(Platform(gX(3), p3y, pw3, 25.f));
       

        float p4y=gY(4);
        ld.platforms.push_back(Platform(gX(6), p4y, pw3, 25.f));
        ld.coins.push_back(Coin(gX(6),p4y-30)); ld.coins.push_back(Coin(gX(7),p4y-30)); ld.coins.push_back(Coin(gX(8),p4y-30));

        float p5y=gY(8);
        ld.platforms.push_back(Platform(gX(9), p5y, pw3, 25.f));
        ld.coins.push_back(Coin(gX(9),p5y-30)); ld.coins.push_back(Coin(gX(10),p5y-30)); ld.coins.push_back(Coin(gX(11),p5y-30));

        float p6y=gY(6);
        ld.platforms.push_back(Platform(gX(12), p6y, pw3, 25.f));
        ld.enemies.push_back(dOnP(gX(12), pw3, p6y));

        float p7y=gY(4);
        ld.platforms.push_back(Platform(gX(15), p7y, pw3, 25.f));
        ld.coins.push_back(Coin(gX(15),p7y-30)); ld.coins.push_back(Coin(gX(16),p7y-30)); ld.coins.push_back(Coin(gX(17),p7y-30));

        float p8y=gY(8);
        ld.platforms.push_back(Platform(gX(18), p8y, pw3, 25.f));
        ld.enemies.push_back(dOnP(gX(18), pw3, p8y));

        float p9y=gY(6);
        ld.platforms.push_back(Platform(gX(24), p9y, pw3, 25.f));
        ld.enemies.push_back(rOnP(gX(24), pw3, p9y));

        float p10y=gY(4);
        ld.platforms.push_back(Platform(gX(27), p10y, pw3, 25.f));
        ld.enemies.push_back(dOnP(gX(27), pw3, p10y));

        ld.coins.push_back(Coin(gX(1),GCY)); ld.coins.push_back(Coin(gX(2),GCY)); ld.coins.push_back(Coin(gX(3),GCY));

        // RIGHT HALF
        ld.coins.push_back(Coin(gX(36),GCY)); ld.coins.push_back(Coin(gX(37),GCY)); ld.coins.push_back(Coin(gX(38),GCY));
        
        // Double bridge platform over water
float bridgeY = gY(2);

// Shifted one platform-length LEFT
ld.platforms.push_back(Platform(gX(41.5), bridgeY, pw3, 25.f));
ld.platforms.push_back(Platform(gX(45), bridgeY, pw3, 25.f));

// ONE dog only — patrols across both platforms
ld.enemies.push_back(dOnP(gX(41.5), pw3 * 2.f, bridgeY));

ld.coins.push_back(Coin(gX(51),GCY));
ld.coins.push_back(Coin(gX(58),GCY));
    }

    return ld;
}

enum class GameState { MainMenu, StoryScreen, Playing, LevelComplete, GameOver, TooManyFails, YouWin };

int main()
{
    sf::RenderWindow window(sf::VideoMode({1280, 720}), "Karachi Ka Hero");
    window.setFramerateLimit(60);

    // ── Sounds ────────────────────────────────────────────────────────────────
    sf::SoundBuffer jumpBuf, dieBuf, killBuf, levelupBuf, coinBuf;
    jumpBuf.loadFromFile   ("/Users/alihumayun/MarioGame/assets/jump.wav");
    dieBuf.loadFromFile    ("/Users/alihumayun/MarioGame/assets/die.wav");
    killBuf.loadFromFile   ("/Users/alihumayun/MarioGame/assets/kill.wav");
    levelupBuf.loadFromFile("/Users/alihumayun/MarioGame/assets/levelup.wav");
    coinBuf.loadFromFile   ("/Users/alihumayun/MarioGame/assets/coin.wav");
    sf::Sound jumpSnd(jumpBuf), dieSnd(dieBuf), killSnd(killBuf),
              levelupSnd(levelupBuf), coinSnd(coinBuf);
    jumpSnd.setVolume(100.f); dieSnd.setVolume(100.f);
    killSnd.setVolume(100.f); levelupSnd.setVolume(100.f); coinSnd.setVolume(100.f);

    // ── Screen backgrounds ────────────────────────────────────────────────────
    sf::Texture menuBgTex, dieBgTex, lvlPassBgTex, youwinBgTex;
    menuBgTex.loadFromFile  ("/Users/alihumayun/MarioGame/assets/menu_bg.jpg");
    dieBgTex.loadFromFile   ("/Users/alihumayun/MarioGame/assets/die_bg.jpg");
    lvlPassBgTex.loadFromFile("/Users/alihumayun/MarioGame/assets/level_pass_bg.jpg");
    youwinBgTex.loadFromFile ("/Users/alihumayun/MarioGame/assets/youwin_bg.jpg");

    sf::Sprite menuBgSpr(menuBgTex), dieBgSpr(dieBgTex),
               lvlPassBgSpr(lvlPassBgTex), youwinBgSpr(youwinBgTex);
    scaleToScreen(menuBgSpr,    menuBgTex);
    scaleToScreen(dieBgSpr,     dieBgTex);
    scaleToScreen(lvlPassBgSpr, lvlPassBgTex);
    scaleToScreen(youwinBgSpr,  youwinBgTex);

    // ── Goal sprites ──────────────────────────────────────────────────────────
    sf::Texture portalTex, chaiwalaGoalTex;
    portalTex.loadFromFile      ("/Users/alihumayun/MarioGame/assets/portal.png");
    chaiwalaGoalTex.loadFromFile("/Users/alihumayun/MarioGame/assets/chaiwala.png");
    sf::Sprite portalSpr(portalTex), chaiwalaGoalSpr(chaiwalaGoalTex);
    { auto ts=portalTex.getSize(); if(ts.x>0&&ts.y>0) portalSpr.setScale(sf::Vector2f(80.f/ts.x,130.f/ts.y)); }
    { auto ts=chaiwalaGoalTex.getSize(); if(ts.x>0&&ts.y>0) chaiwalaGoalSpr.setScale(sf::Vector2f(70.f/ts.x,160.f/ts.y)); }

    // ── Game background (parallax) ────────────────────────────────────────────
    sf::Texture bgTexture;
    sf::Sprite  bgSprite(bgTexture);
    float bgScaleX = 1.f;
    auto loadBg = [&](int lv) {
        bgTexture.loadFromFile(getBgFile(lv));
        bgSprite = sf::Sprite(bgTexture);
        auto ts = bgTexture.getSize();
        float sy = 720.f / ts.y;
        bgSprite.setScale(sf::Vector2f(sy*(float)ts.x/ts.y, sy));
        bgScaleX = bgSprite.getGlobalBounds().size.x;
    };

    // ── Font ──────────────────────────────────────────────────────────────────
    sf::Font font;
    font.openFromFile("/System/Library/Fonts/Helvetica.ttc");

    auto mkTxt = [&](const std::string& s, unsigned sz,
                     sf::Color fill, float ox=2.f) {
        sf::Text t(font);
        t.setString(s); t.setCharacterSize(sz);
        t.setFillColor(fill); t.setOutlineColor(sf::Color::Black);
        t.setOutlineThickness(ox);
        return t;
    };

    // ── Main Menu texts (RIGHT side — x≥650) ─────────────────────────────────
    sf::Text titleTxt  = mkTxt("Karachi Ka Hero",      88, sf::Color::Yellow, 4.f);
    sf::Text subTxt    = mkTxt("The Ali Asad Saga",    36, sf::Color::White,  2.f);
    sf::Text menuEnter = mkTxt("Press ENTER to Start", 32, sf::Color::White,  2.f);
    titleTxt.setStyle(sf::Text::Bold);
    subTxt.setStyle(sf::Text::Italic);
    titleTxt.setPosition (sf::Vector2f(50.f, 160.f));
    subTxt.setPosition   (sf::Vector2f(50.f, 275.f));
    menuEnter.setPosition(sf::Vector2f(50.f, 560.f));

    // ── Story screen texts (RIGHT side) ───────────────────────────────────────
    struct StoryLine { std::string text; sf::Color color; };
    std::vector<StoryLine> storyData = {
        {"Karachi is facing its worst crisis yet —",          sf::Color::White},
        {"a chai shortage!",                                   sf::Color::Yellow},
        {"",                                                   sf::Color::White},
        {"The city's beloved chai wala has been kidnapped",   sf::Color::White},
        {"by rogue rickshaw drivers and their stray dogs.",   sf::Color::White},
        {"",                                                   sf::Color::White},
        {"Help Ali navigate through Saddar, Clifton,",        sf::Color::White},
        {"Korangi, Lyari and Sea View to find him",           sf::Color::White},
        {"before it's too late.",                             sf::Color::White},
        {"",                                                   sf::Color::White},
        {"Collect chai to keep your energy up.",              sf::Color(255,215,0)},
        {"Dodge the rickshaws and stray dogs at all costs.",  sf::Color(255,120,120)},
        {"",                                                   sf::Color::White},
        {"Karachi cannot survive without its chai.",          sf::Color::White},
    };
    std::vector<sf::Text> storyTexts;
    float sy = 55.f;
    for (auto& sl : storyData) {
        auto t = mkTxt(sl.text, 24, sl.color);
        t.setPosition(sf::Vector2f(640.f, sy));
        storyTexts.push_back(t);
        sy += sl.text.empty() ? 15.f : 38.f;
    }
    sf::Text storyEnter = mkTxt("Press ENTER to Begin", 32, sf::Color::Yellow);
    storyEnter.setPosition(sf::Vector2f(640.f, 648.f));

    // ── HUD ───────────────────────────────────────────────────────────────────
    sf::Text scoreTxt = mkTxt("SCORE: 0", 28, sf::Color::White);
    sf::Text levelTxt = mkTxt("",         28, sf::Color::Yellow);
    sf::Text livesTxt = mkTxt("",         22, sf::Color::White);
    sf::Text trenchTxt= mkTxt("",         26, sf::Color(0,200,255));
    scoreTxt.setPosition (sf::Vector2f(20.f,  15.f));
    levelTxt.setPosition (sf::Vector2f(490.f, 15.f));
    livesTxt.setPosition (sf::Vector2f(1060.f,15.f));
    trenchTxt.setPosition(sf::Vector2f(380.f, 673.f));

    // ── Game Over — text LEFT, person RIGHT ───────────────────────────────────
    sf::Text goBig  = mkTxt("You got caught.",                  58, sf::Color::Yellow, 3.f);
    sf::Text goSub  = mkTxt("The chai wala is still waiting...",26, sf::Color::White);
    sf::Text goScr  = mkTxt("",                                 28, sf::Color::White);
    sf::Text goR    = mkTxt("Press R to Try Again",             28, sf::Color::Yellow);
    goBig.setPosition(sf::Vector2f(40.f, 200.f));
    goSub.setPosition(sf::Vector2f(40.f, 310.f));
    goScr.setPosition(sf::Vector2f(40.f, 400.f));
    goR.setPosition  (sf::Vector2f(40.f, 490.f));

    // ── Too Many Fails — text LEFT ────────────────────────────────────────────
    sf::Text tmfBig  = mkTxt("Bhai itna toh nahi\nhona chahiye tha...", 40, sf::Color::Yellow, 3.f);
    sf::Text tmfS1   = mkTxt("Even the chai wala has lost hope.",        26, sf::Color::White);
    sf::Text tmfS2   = mkTxt("Back to Level 1. Try harder this time.",   26, sf::Color::White);
    sf::Text tmfS3   = mkTxt("Returning to start...",                    22, sf::Color(180,180,180), 1.f);
    tmfBig.setPosition(sf::Vector2f(40.f, 180.f));
    tmfS1.setPosition (sf::Vector2f(40.f, 320.f));
    tmfS2.setPosition (sf::Vector2f(40.f, 380.f));
    tmfS3.setPosition (sf::Vector2f(40.f, 460.f));

    // ── Level Complete — text RIGHT, person LEFT ──────────────────────────────
    sf::Text lcBig  = mkTxt("LEVEL CLEARED!",          56, sf::Color::Yellow, 3.f);
    sf::Text lcSub  = mkTxt("",                        24, sf::Color::White);
    sf::Text lcScr  = mkTxt("",                        28, sf::Color::White);
    sf::Text lcEntr = mkTxt("Press ENTER to continue", 26, sf::Color::Yellow);
    lcBig.setPosition (sf::Vector2f(600.f, 130.f));
    lcSub.setPosition (sf::Vector2f(600.f, 250.f));
    lcScr.setPosition (sf::Vector2f(600.f, 450.f));
    lcEntr.setPosition(sf::Vector2f(600.f, 540.f));

    // ── You Win — text RIGHT, people LEFT ────────────────────────────────────
    sf::Text ywBig  = mkTxt("YOU WIN!",                          68, sf::Color::Yellow, 4.f);
    sf::Text ywS1   = mkTxt("Chai Wala is Saved!",               38, sf::Color::White);
    sf::Text ywS2   = mkTxt("Ali Asad - true Karachi Ka Hero.",  26, sf::Color::White);
    sf::Text ywScr  = mkTxt("",                                  28, sf::Color::White);
    sf::Text ywEntr = mkTxt("Press ENTER for Main Menu",         24, sf::Color::Yellow);
    ywBig.setPosition (sf::Vector2f(740.f, 130.f));
    ywS1.setPosition  (sf::Vector2f(720.f, 240.f));
    ywS2.setPosition  (sf::Vector2f(700.f, 320.f));
    ywScr.setPosition (sf::Vector2f(740.f, 410.f));
    ywEntr.setPosition(sf::Vector2f(680.f, 500.f));

    // ── State ─────────────────────────────────────────────────────────────────
    GameState state       = GameState::MainMenu;
    int   currentLevel    = 1;
    float groundY         = 650.f;
    float trenchTimer     = 0.f;
    int   failCount       = 0;
    float failScreenTimer = 0.f;

    Player    player(100.f, 580.f);
    LevelData ld = buildLevel(currentLevel);
    loadBg(currentLevel);

    sf::View  camera(sf::FloatRect({0.f,0.f},{1280.f,720.f}));
    sf::Clock clock;

    while (window.isOpen())
    {
        float dt = clock.restart().asSeconds();
        if (dt > 0.05f) dt = 0.05f;

        // ── Events ────────────────────────────────────────────────────────────
        while (const std::optional ev = window.pollEvent())
        {
            if (ev->is<sf::Event::Closed>()) window.close();

            if (auto* key = ev->getIf<sf::Event::KeyPressed>())
            {
                if (key->code == sf::Keyboard::Key::Enter && state == GameState::MainMenu)
                {
                    state = GameState::StoryScreen;
                }
                else if (key->code == sf::Keyboard::Key::Enter && state == GameState::StoryScreen)
                {
                    currentLevel=1; failCount=0;
                    player = Player(200.f,580.f);
                    clearLevel(ld); ld=buildLevel(currentLevel);
                    loadBg(currentLevel); trenchTimer=0.f;
                    state = GameState::Playing;
                }
                else if (key->code == sf::Keyboard::Key::Enter && state == GameState::LevelComplete)
                {
                    currentLevel++;
                    if (currentLevel > 5) state = GameState::YouWin;
                    else {
                        player = Player(200.f,580.f);
                        clearLevel(ld); ld=buildLevel(currentLevel);
                        loadBg(currentLevel); trenchTimer=0.f;
                        state = GameState::Playing;
                    }
                }
                else if (key->code == sf::Keyboard::Key::R && state == GameState::GameOver)
                {
                    player = Player(200.f,580.f);
                    clearLevel(ld); ld=buildLevel(currentLevel);
                    trenchTimer=0.f; state = GameState::Playing;
                }
                else if (key->code == sf::Keyboard::Key::Enter && state == GameState::YouWin)
                {
                    state=GameState::MainMenu; currentLevel=1; failCount=0;
                }

                if (key->code == sf::Keyboard::Key::Space && state == GameState::Playing)
                    jumpSnd.play();
            }
        }

        // ── Update ────────────────────────────────────────────────────────────
        if (state == GameState::Playing)
        {
            player.update(dt, groundY);

            float px   = player.getPosition().x;
            float camX = std::max(640.f, px+20.f);
            camera.setCenter(sf::Vector2f(camX, 360.f));

            float maxOff = std::max(0.f, bgScaleX-1280.f);
            float rawOff = (camX-640.f)*0.3f;
            bgSprite.setPosition(sf::Vector2f(-std::min(rawOff,maxOff), 0.f));

            // Platform collision — TOP landing + BOTTOM block
            for (auto& plat : ld.platforms)
            {
                sf::FloatRect pb = player.getBounds();
                sf::FloatRect tb = plat.getBounds();
                if (pb.findIntersection(tb))
                {
                    float pCY     = pb.position.y + pb.size.y/2.f;
                    float platTop = tb.position.y;
                    float platBot = tb.position.y + tb.size.y;

                    if (pCY < platTop && player.getVelocityY() >= 0)
                    {
                        // Land on top
                        player.setPositionY(platTop - pb.size.y);
                        player.stopVertical();
                        player.setOnGround(true);
                    }
                    else if (pCY > platBot && player.getVelocityY() < 0)
                    {
                        // Hit underside — block
                        player.setPositionY(platBot);
                        player.stopVertical();
                    }
                }
            }

            // Ground collision
            for (auto& seg : ld.ground)
            {
                sf::FloatRect pb = player.getBounds();
                float segR = seg.x + seg.width;
                if (pb.position.x+pb.size.x > seg.x && pb.position.x < segR)
                    if (pb.position.y+pb.size.y >= groundY)
                    {
                        player.setPositionY(groundY - pb.size.y);
                        player.stopVertical();
                        player.setOnGround(true);
                    }
            }

            // Water death
            {
                sf::FloatRect pb = player.getBounds();
                float pCX = pb.position.x + pb.size.x/2.f;
                bool overGnd = false;
                for (auto& seg : ld.ground)
                    if (pCX > seg.x && pCX < seg.x+seg.width)
                        overGnd = true;
                if (!overGnd && pb.position.y+pb.size.y >= groundY)
                {
                    dieSnd.play(); failCount++;
                    state = (failCount>=5) ? GameState::TooManyFails : GameState::GameOver;
                    if (state==GameState::TooManyFails) failScreenTimer=0.f;
                }
            }

            // Enemy update + collision
            for (auto* en : ld.enemies)
            {
                en->update(dt);
                if (en->isAlive())
                {
                    sf::FloatRect pb = player.getBounds();
                    sf::FloatRect eb = en->getBounds();
                    if (pb.findIntersection(eb))
                    {
                        float pBot = pb.position.y+pb.size.y;
                        float eTop = eb.position.y;
                        if (pBot-eTop < 20.f && player.getVelocityY() > 0)
                        { en->setAlive(false); player.addScore(200); killSnd.play(); }
                        else
                        {
                            dieSnd.play(); failCount++;
                            state = (failCount>=5) ? GameState::TooManyFails : GameState::GameOver;
                            if (state==GameState::TooManyFails) failScreenTimer=0.f;
                        }
                    }
                }
            }

            // Coin collision
            for (auto& coin : ld.coins)
                if (!coin.isCollected())
                    if (player.getBounds().findIntersection(coin.getBounds()))
                    { coin.collect(); player.addScore(100); coinSnd.play(); }

            // Goal
            if (player.getPosition().x >= ld.goalX)
            { levelupSnd.play(); failCount=0; state=GameState::LevelComplete; }

            if (!ld.trenchName.empty()) trenchTimer += dt;
        }

        // Too many fails auto-transition
        if (state == GameState::TooManyFails)
        {
            failScreenTimer += dt;
            if (failScreenTimer >= 3.f)
            {
                currentLevel=1; failCount=0;
                player = Player(200.f,580.f);
                clearLevel(ld); ld=buildLevel(currentLevel);
                loadBg(currentLevel); trenchTimer=0.f;
                state=GameState::Playing;
            }
        }

        // ── Draw ──────────────────────────────────────────────────────────────
        window.setView(window.getDefaultView());
        window.clear(sf::Color::Black);

        if (state == GameState::MainMenu)
        {
            window.draw(menuBgSpr);
            sf::RectangleShape ov(sf::Vector2f(500.f,720.f));
            ov.setFillColor(sf::Color(0,0,0,110));
            window.draw(ov);
            window.draw(titleTxt);
            window.draw(subTxt);
            window.draw(menuEnter);
        }
        else if (state == GameState::StoryScreen)
        {
            window.draw(menuBgSpr);
            sf::RectangleShape ov(sf::Vector2f(640.f,720.f));
            ov.setPosition(sf::Vector2f(640.f,0.f));
            ov.setFillColor(sf::Color(0,0,0,140));
            window.draw(ov);
            for (auto& t : storyTexts) window.draw(t);
            window.draw(storyEnter);
        }
        else if (state == GameState::GameOver)
        {
            window.draw(dieBgSpr);
            goScr.setString("SCORE: " + std::to_string(player.getScore()));
            window.draw(goBig); window.draw(goSub);
            window.draw(goScr); window.draw(goR);
        }
        else if (state == GameState::TooManyFails)
        {
            window.draw(dieBgSpr);
            window.draw(tmfBig); window.draw(tmfS1);
            window.draw(tmfS2);  window.draw(tmfS3);
        }
        else if (state == GameState::LevelComplete)
        {
            window.draw(lvlPassBgSpr);
            lcSub.setString(getLevelClearText(currentLevel));
            lcScr.setString("SCORE: " + std::to_string(player.getScore()));
            window.draw(lcBig);  window.draw(lcSub);
            window.draw(lcScr);  window.draw(lcEntr);
        }
        else if (state == GameState::YouWin)
        {
            window.draw(youwinBgSpr);
            ywScr.setString("Final Score: " + std::to_string(player.getScore()));
            window.draw(ywBig);  window.draw(ywS1);
            window.draw(ywS2);   window.draw(ywScr);
            window.draw(ywEntr);
        }
        else // Playing
        {
            // Background
            window.draw(bgSprite);
            window.setView(camera);

            // Water in trenches
            for (int i=0; i<(int)ld.ground.size()-1; i++)
            {
                float gs = ld.ground[i].x + ld.ground[i].width;
                float ge = ld.ground[i+1].x;
                if (ge > gs)
                {
                    sf::RectangleShape w(sf::Vector2f(ge-gs, 120.f));
                    w.setPosition(sf::Vector2f(gs, groundY));
                    w.setFillColor(currentLevel==4
                        ? sf::Color(80,60,20,230)
                        : sf::Color(30,100,200,220));
                    window.draw(w);
                }
            }

            // Ground segments
            for (auto& seg : ld.ground)
            {
                sf::RectangleShape g(sf::Vector2f(seg.width, 70.f));
                g.setPosition(sf::Vector2f(seg.x, groundY));
                g.setFillColor(sf::Color(34,139,34));
                window.draw(g);
        }

        // Goal
        if (currentLevel < 5)
        { portalSpr.setPosition(sf::Vector2f(ld.goalX-40.f, groundY-130.f)); window.draw(portalSpr); }
        else
        { chaiwalaGoalSpr.setPosition(sf::Vector2f(ld.goalX-35.f, groundY-160.f)); window.draw(chaiwalaGoalSpr); }

        for (auto& p : ld.platforms) p.draw(window);
        for (auto* e : ld.enemies)   e->draw(window);
        for (auto& c : ld.coins)     c.draw(window);
        player.draw(window);

        // HUD
        window.setView(window.getDefaultView());
        scoreTxt.setString("SCORE: " + std::to_string(player.getScore()));
        levelTxt.setString("Level " + std::to_string(currentLevel) + " - " + getLevelName(currentLevel));
        livesTxt.setString("Lives: " + std::to_string(5-failCount) + "/5");
        window.draw(scoreTxt); window.draw(levelTxt); window.draw(livesTxt);
        if (!ld.trenchName.empty() && trenchTimer < 3.f)
        { trenchTxt.setString("Watch out: " + ld.trenchName); window.draw(trenchTxt); }
    }

    window.display();
}

clearLevel(ld);
return 0;
}