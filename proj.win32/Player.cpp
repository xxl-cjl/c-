#include "Player.h"

USING_NS_CC;

Player* Player::create()
{
    Player* p = new Player();
    if (p && p->init())
    {
        p->autorelease();
        return p;
    }
    CC_SAFE_DELETE(p);
    return nullptr;
}

void Player::isHome(bool is) {
    if (is)this->setScale(4.0f);
    else this->setScale(2.0f);
}

bool Player::init()
{
    if (!Sprite::initWithFile("move/st01.png", Rect(0, 0, 20, 42)))
        return false;
    this->setAnchorPoint(Vec2(0.5, 0.5));

    loadAllAnimations();
    obstacles1.push_back(Rect(2073, 1150, 176, 238));
    obstacles1.push_back(Rect(1856.02f, 614.00f, 246.0f, 269.0f));
    obstacles1.push_back(Rect(2218.03f, 212.00f, 114.0f, 149.0f));
    obstacles1.push_back(Rect(2200.03f, 900.00f, 15.99f, 100.0f));
    obstacles1.push_back(Rect(2222.03f, 933.00f, 466.0f, 41.0f));
    obstacles1.push_back(Rect(2677.03f, 621.00f, 14.0f, 294.0f));
    obstacles1.push_back(Rect(2240.03f, 650.00f, 400.0f, 1.0f));
    obstacles1.push_back(Rect(2202.03f, 660.00f, 15.99f, 120.0f));


    // 第1个矩形：748.01 8.99 ~ 0.00 8.99
    obstacles1.push_back(Rect(
        0.009911f,
        8.990845f,
        748.019470f - 0.009911f,
        122.990845f - 8.990845f
    ));

    // 第2个矩形：67.00 95.99 ~ -1.99 757.99
    obstacles1.push_back(Rect(
        -1.992102f,
        95.994141f,
        67.007973f - (-1.992102f),
        757.996460f - 95.994141f
    ));

    // 第3个矩形：766.01 147.99 ~ 689.01 90.99
    obstacles1.push_back(Rect(
        699.019592f,
        90.994019f,
        766.017761f - 689.019592f,
        747.996277f - 90.994019f - 10.0f
    ));

    // 第4个矩形：752.01 770.99 ~ 430.01 675.99
    obstacles1.push_back(Rect(
        430.016571f,
        700.998169f,
        752.013611f - 430.016571f,
        770.999634f - 675.998169 - 20.0f
    ));

    // 第5个矩形：334.00 759.99 ~ 61.01 674.99
    obstacles1.push_back(Rect(
        61.011845f,
        700.997131f,
        334.009125f - 61.011845f,
        759.998474f - 674.997131 - 20.0f
    ));

    // 第1个矩形：(265.009064,1144.003418) ~ (473.010284,1347.004639)
    obstacles1.push_back(Rect(
        265.009064f,
        1144.003418f,
        473.010284f - 265.009064f,
        1347.004639f - 1144.003418f
    ));

    // 第2个矩形：(774.015930,1215.000488) ~ (897.020813,1349.001587)
    obstacles1.push_back(Rect(
        774.015930f,
        1215.000488f,
        897.020813f - 774.015930f,
        1349.001587f - 1215.000488f
    ));

    // 第3个矩形：(1447.019409,131.990723) ~ (1650.025513,1023.000549)
    obstacles1.push_back(Rect(
        1447.019409f,
        131.990723f,
        1650.025513f - 1447.019409f,
        1023.000549f - 131.990723f
    ));

    // 第4个矩形：(1456.018555,1138.002319) ~ (1639.024292,1497.006836)
    obstacles1.push_back(Rect(
        1456.018555f,
        1138.002319f,
        1639.024292f - 1456.018555f,
        1497.006836f - 1138.002319f
    ));

    // 第5个矩形：(1654.019653,684.997314) ~ (1843.021606,847.997864)
    obstacles1.push_back(Rect(
        1654.019653f,
        684.997314f,
        1843.021606f - 1654.019653f,
        847.997864f - 684.997314f
    ));

    // 第1个矩形：(1280.019775,1439.003052) ~ (1303.023071,1496.005859)
    obstacles1.push_back(Rect(
        1280.019775f,
        1439.003052f,
        1303.023071f - 1280.019775f,
        1496.005859f - 1439.003052f
    ));

    // 第2个矩形：(1285.024780,1128.002197) ~ (1300.020142,1363.005859)
    obstacles1.push_back(Rect(
        1285.024780f,
        1128.002197f,
        1300.020142f - 1285.024780f,
        1363.005859f - 1128.002197f
    ));

    obstacles.push_back(Rect(
        633.0f,  // x
        107.0f,  // y (取两个y中较小的作为origin.y)
        695.0f - 633.0f,   // width
        1429.0f - 107.0f   // height
    ));

    // 第2个矩形: (702.0, 160.0) 和 (1193.0, 98.0)
    obstacles.push_back(Rect(
        702.0f,
        150.0f,
        1193.0f - 702.0f,
        160.0f - 98.0f
    ));

    // 第3个矩形: (1397.0, 157.0) 和 (2076.0, 110.0)
    obstacles.push_back(Rect(
        1397.0f,
        150.0f,
        2076.0f - 1397.0f,
        160.0f - 98.0f
    ));

    // 第4个矩形: (2077.0, 1423.0) 和 (2027.0, 172.0)
    obstacles.push_back(Rect(
        2027.0f,
        172.0f,
        2077.0f - 2027.0f,
        1423.0f - 172.0f
    ));

    // 第5个矩形: (696.0, 1426.0) 和 (1450.0, 1318.0)
    obstacles.push_back(Rect(
        696.0f,
        1426.0f - 60.0f,
        1450.0f - 696.0f,
        1426.0f - 1380.0 + 60.0f
    ));

    // 第6个矩形: (1456.0, 1424.0) 和 (2077.0, 1370.0)
    obstacles.push_back(Rect(
        1456.0f,
        1430.0f,
        2077.0f - 1456.0f,
        1426.0f - 1380.0f
    ));


    // 2. (699.0, 994.0) 和 (1199.0, 1046.0)
    obstacles.push_back(Rect(
        699.0f,
        1050.0f,
        1199.0f - 699.0f,
        1046.0f - 994.0f
    ));

    // 3. (1331.0, 995.0) 和 (1514.0, 1046.0)
    obstacles.push_back(Rect(
        1331.0f,
        1055.0f,
        1514.0f - 1331.0f,
        1046.0f - 995.0f
    ));

    // 4. (1526.0, 991.0) 和 (1577.0, 1365.0)
    obstacles.push_back(Rect(
        1526.0f,
        940,
        1577.0f - 1526.0f,
        700.0f
    ));

    // 5. (1522.0, 938.0) 和 (1704.0, 982.0)
    obstacles.push_back(Rect(
        1522.0f,
        980.0f,
        1704.0f - 1522.0f,
        40.0f
    ));

    // 6. (1838.0, 937.0) 和 (2018.0, 988.0)
    obstacles.push_back(Rect(
        1838.0f,
        980.0f,
        2018.0f - 1838.0f,
        40.0f
    ));

    // 7. (1149.0, 626.0) 和 (1443.0, 774.0)
    obstacles.push_back(Rect(
        1149.0f,
        700.0f - 60.0f,
        1443.0f - 1149.0f,
        774.0f - 626.0 + 40.0f
    ));

    // 8. (694.0, 500.0) 和 (818.0, 669.0)
    obstacles.push_back(Rect(
        694.0f,
        500.0f,
        818.0f - 694.0f,
        669.0f - 500.0f
    ));

    // 9. (1857.0, 186.0) 和 (1995.0, 463.0)
    obstacles.push_back(Rect(
        1857.0f,
        186.0f,
        1995.0f - 1857.0f,
        463.0f - 186.0f
    ));

    // 1、(66.006966,942.999329) ~ (307.011688,1138.002319)
    obstacles2.push_back(Rect(
        66.006966f,
        942.999329f,
        307.011688f - 66.006966f,
        1138.002319f - 942.999329f
    ));

    // 2、(1.010918,838.998718) ~ (114.005730,871.997253)
    obstacles2.push_back(Rect(
        1.010918f,
        838.998718f,
        114.005730f - 1.010918f,
        871.997253f - 838.998718f
    ));

    // 3、(2.011924,839.999695) ~ (44.014557,1203.003296)
    obstacles2.push_back(Rect(
        2.011924f,
        839.999695f,
        44.014557f - 2.011924f - 20.0f,
        1203.003296f - 839.999695f
    ));

    // 4、(1.010918,1163.002686) ~ (507.014771,1207.002441)
    obstacles2.push_back(Rect(
        1.010918f,
        1163.002686f,
        507.014771f - 1.010918f,
        1207.002441f - 1163.002686f
    ));

    // 5、(479.016327,829.999573) ~ (506.013763,1175.000000)
    obstacles2.push_back(Rect(
        479.016327f,
        829.999573f,
        506.013763f - 479.016327f,
        1175.000000f - 829.999573f
    ));

    // 6、(35.005497,509.994629) ~ (362.017487,722.995911)
    obstacles2.push_back(Rect(
        35.005497f,
        509.994629f,
        362.017487f - 35.005497f,
        722.995911f - 509.994629f
    ));

    // 7、(1.010918,430.994385) ~ (109.010605,466.995972)
    obstacles2.push_back(Rect(
        1.010918f,
        430.994385f,
        109.010605f - 1.010918f,
        466.995972f - 430.994385f
    ));

    // 8、(4.013937,433.997437) ~ (43.013550,755.999390)
    obstacles2.push_back(Rect(
        4.013937f,
        433.997437f,
        43.013550f - 4.013937f,
        755.999390f - 433.997437f
    ));

    // 9、(8.008053,720.998840) ~ (494.011597,758.997437)
    obstacles2.push_back(Rect(
        8.008053f,
        720.998840f,
        494.011597f - 8.008053f,
        758.997437f - 720.998840f
    ));

    // 10、(473.010284,429.993408) ~ (503.010742,749.998291)
    obstacles2.push_back(Rect(
        473.010284f,
        429.993408f,
        503.010742f - 473.010284f,
        749.998291f - 429.993408f
    ));

    // 11、(393.009064,427.996338) ~ (476.013306,468.997925)
    obstacles2.push_back(Rect(
        393.009064f,
        427.996338f,
        476.013306f - 393.009064f,
        468.997925f - 427.996338f
    ));
    // 1、(9.009059,1264.000366) ~ (363.008575,1345.002563)
    obstacles2.push_back(Rect(
        9.009059f,
        1264.000366f,
        363.008575f - 9.009059f,
        1345.002563f - 1264.000366f
    ));

    // 2、(373.008728,1282.003540) ~ (419.015411,1371.003906)
    obstacles2.push_back(Rect(
        373.008728f,
        1282.003540f,
        419.015411f - 373.008728f,
        1371.003906f - 1282.003540f
    ));

    // 3、(428.014557,1335.002441) ~ (494.011597,1394.002319)
    obstacles2.push_back(Rect(
        428.014557f,
        1335.002441f,
        494.011597f - 428.014557f,
        1394.002319f - 1335.002441f
    ));

    // 4、(582.010986,1337.004395) ~ (816.018555,1433.001953)
    obstacles2.push_back(Rect(
        582.010986f,
        1337.004395f,
        816.018555f - 582.010986f,
        1433.001953f - 1337.004395f
    ));

    // 5、(829.011841,1368.005859) ~ (863.016296,1472.006470)
    obstacles2.push_back(Rect(
        829.011841f,
        1368.005859f,
        863.016296f - 829.011841f,
        1472.006470f - 1368.005859f
    ));

    // 6、(1514.017456,1190.000122) ~ (1749.026001,1494.003906)
    obstacles2.push_back(Rect(
        1514.017456f,
        1190.000122f,
        1749.026001f - 1514.017456f,
        1494.003906f - 1190.000122f
    ));

    // 7、(1687.023071,903.999695) ~ (1867.025879,1154.003540)
    obstacles2.push_back(Rect(
        1687.023071f,
        903.999695f,
        1867.025879f - 1687.023071f,
        1154.003540f - 903.999695f
    ));

    // 8、(1658.023682,622.999329) ~ (1867.025879,831.000549)
    obstacles2.push_back(Rect(
        1658.023682f,
        622.999329f,
        1867.025879f - 1658.023682f,
        831.000549f - 622.999329f
    ));

    // 9、(2085.027344,618.995300) ~ (2209.023193,752.996399)
    obstacles2.push_back(Rect(
        2085.027344f,
        618.995300f,
        2209.023193f - 2085.027344f,
        752.996399f - 618.995300f
    ));

    // 10、(1832.020386,1386.004150) ~ (2029.030396,1496.005859)
    obstacles2.push_back(Rect(
        1832.020386f,
        1386.004150f,
        2029.030396f - 1832.020386f,
        1496.005859f - 1386.004150f
    ));

    // 11、(2106.028564,1005.002258) ~ (2205.029053,1496.005859)
    obstacles2.push_back(Rect(
        2106.028564f,
        1005.002258f,
        2205.029053f - 2106.028564f,
        1496.005859f - 1005.002258f
    ));

    // 12、(2180.023682,799.999084) ~ (2320.025879,921.997986)
    obstacles2.push_back(Rect(
        2180.023682f,
        799.999084f,
        2320.025879f - 2180.023682f,
        921.997986f - 799.999084f
    ));

    // 13、(2240.024658,714.997803) ~ (2362.028564,833.998596)
    obstacles2.push_back(Rect(
        2240.024658f,
        714.997803f,
        2362.028564f - 2240.024658f,
        833.998596f - 714.997803f
    ));

    // 14、(2410.027344,620.997314) ~ (2559.028564,700.998535)
    obstacles2.push_back(Rect(
        2410.027344f,
        620.997314f,
        2559.028564f - 2410.027344f,
        700.998535f - 620.997314f
    ));

    // 15、(2499.027832,551.997253) ~ (2689.030762,673.996155)
    obstacles2.push_back(Rect(
        2499.027832f,
        551.997253f,
        2689.030762f - 2499.027832f,
        673.996155f - 551.997253f
    ));

    // 16、(2282.027344,365.993408) ~ (2684.035645,413.997070)
    obstacles2.push_back(Rect(
        2282.027344f,
        365.993408f,
        2684.035645f - 2282.027344f,
        413.997070f - 365.993408f
    ));

    // 17、(2569.028809,415.994141) ~ (2692.033691,555.996277)
    obstacles2.push_back(Rect(
        2569.028809f,
        415.994141f,
        2692.033691f - 2569.028809f,
        555.996277f - 415.994141f
    ));

    // 18、(2165.028564,111.995361) ~ (2690.031738,288.995117)
    obstacles2.push_back(Rect(
        2165.028564f,
        111.995361f,
        2690.031738f - 2165.028564f,
        288.995117f - 111.995361f
    ));

    // 19、(2028.029419,109.993408) ~ (2152.025391,144.993896)
    obstacles2.push_back(Rect(
        2028.029419f,
        109.993408f,
        2152.025391f - 2028.029419f,
        144.993896f - 109.993408f
    ));
    // 1、(2106.028564,149.994019) ~ (2159.032471,272.993896)
    obstacles2.push_back(Rect(
        2106.028564f,
        149.994019f,
        2159.032471f - 2106.028564f,
        272.993896f - 149.994019f
    ));

    // 2、(966.020874,430.994385) ~ (998.013428,540.996094)
    obstacles2.push_back(Rect(
        966.020874f,
        430.994385f,
        998.013428f - 966.020874f,
        540.996094f - 430.994385f
    ));

    // 3、(1003.018494,508.998535) ~ (1234.023071,545.996155)
    obstacles2.push_back(Rect(
        1003.018494f,
        508.998535f,
        1234.023071f - 1003.018494f,
        545.996155f - 508.998535f
    ));

    // 4、(1353.023926,515.995667) ~ (1807.025024,550.996216)
    obstacles2.push_back(Rect(
        1353.023926f,
        515.995667f,
        1807.025024f - 1353.023926f,
        550.996216f - 515.995667f
    ));

    // 5、(1796.023804,462.996826) ~ (1813.021118,537.997986)
    obstacles2.push_back(Rect(
        1796.023804f,
        462.996826f,
        1813.021118f - 1796.023804f,
        537.997986f - 462.996826f
    ));

    // 6、(1794.021851,132.991699) ~ (1821.029175,377.995483)
    obstacles2.push_back(Rect(
        1794.021851f,
        132.991699f,
        1821.029175f - 1794.021851f,
        377.995483f - 132.991699f
    ));

    // 7、(968.013000,135.994751) ~ (991.016296,341.994019)
    obstacles2.push_back(Rect(
        968.013000f,
        135.994751f,
        991.016296f - 968.013000f,
        341.994019f - 135.994751f
    ));

    // 8、(998.013428,131.990723) ~ (1079.015747,201.991821)
    obstacles2.push_back(Rect(
        998.013428f,
        131.990723f,
        1079.015747f - 998.013428f,
        201.991821f - 131.990723f
    ));

    // 9、(1113.020142,260.991699) ~ (1671.026855,320.992676)
    obstacles2.push_back(Rect(
        1113.020142f,
        260.991699f,
        1671.026855f - 1113.020142f,
        320.992676f - 260.991699f
    ));

    // 10、(739.020325,846.996826) ~ (816.018555,975.997864)
    obstacles2.push_back(Rect(
        739.020325f,
        846.996826f,
        816.018555f - 739.020325f,
        975.997864f - 846.996826f
    ));
    // 1、(71.012001,176.991455) ~ (143.015091,330.992798)
    obstacles2.push_back(Rect(
        71.012001f,
        176.991455f,
        143.015091f - 71.012001f,
        330.992798f - 176.991455f
    ));

    // 2、(216.009293,153.993042) ~ (294.008514,347.995117)
    obstacles2.push_back(Rect(
        216.009293f,
        153.993042f,
        294.008514f - 216.009293f,
        347.995117f - 153.993042f
    ));

    // 3、(386.011902,185.995483) ~ (461.018036,349.997070)
    obstacles2.push_back(Rect(
        386.011902f,
        185.995483f,
        461.018036f - 386.011902f,
        349.997070f - 185.995483f
    ));

    // 4、(1515.018433,429.993408) ~ (1643.018433,516.996704)
    obstacles2.push_back(Rect(
        1515.018433f,
        429.993408f,
        1643.018433f - 1515.018433f,
        516.996704f - 429.993408f
    ));
    _moveDir = Vec2::ZERO;
    _isMoving = false;
    return true;
}

bool Player::isPositionValid(Vec2 pos)
{
    // 1. 手动设置玩家碰撞盒（避免用getBoundingBox带来的锚点/缩放问题）
    const float PLAYER_COLLISION_WIDTH = 20.0f;
    const float PLAYER_COLLISION_HEIGHT = 30.0f;

    Rect playerRect(
        pos.x - PLAYER_COLLISION_WIDTH / 2,
        pos.y - PLAYER_COLLISION_HEIGHT / 2,
        PLAYER_COLLISION_WIDTH,
        PLAYER_COLLISION_HEIGHT
    );

    // 2. 遍历所有障碍物
    if (idex == 0) {
        for (const auto& rect : obstacles)
        {
            // 3. 检测碰撞
            if (playerRect.intersectsRect(rect))
            {
                return false; // 碰到障碍物，不能走
            }
        }
    }
    else if (idex == 1) {
        for (const auto& rect : obstacles1)
        {
            // 3. 检测碰撞
            if (playerRect.intersectsRect(rect))
            {
                return false; // 碰到障碍物，不能走
            }
        }
    }
    else if (idex == 2) {
        for (const auto& rect : obstacles2)
        {
            // 3. 检测碰撞
            if (playerRect.intersectsRect(rect))
            {
                return false; // 碰到障碍物，不能走
            }
        }
    }
    // 4. 额外：可以加地图边界检测
    const float MAP_LEFT = 0;
    const float MAP_RIGHT = 2700;
    const float MAP_BOTTOM = 0;
    const float MAP_TOP = 1500;
    if (pos.x < MAP_LEFT || pos.x > MAP_RIGHT ||
        pos.y < MAP_BOTTOM || pos.y > MAP_TOP)
    {
        return false;
    }

    return true; // 可以走
}

bool Player::changeHometofarm() {
    Vec2 pos = this->getPosition();
    if (pos.y < 100.0f)return true;
    else return false;
}
bool Player::changeFarmtotown() {
    Vec2 pos = this->getPosition();
    if (pos.x >= 2660 && pos.y >= 1029 && pos.y <= 1140)return true;
    else return false;
}
bool Player::changeTowntofarm()
{
    Vec2 pos = this->getPosition();
    if (pos.x <=10 && pos.y >= 1190 && pos.y <= 1260)return true;
    else return false;
    return false;
}
bool Player::Sleep() {
    Vec2 pos = this->getPosition();
    if (pos.x >= 1751 && pos.x <= 1862 &&  pos.y >= 1233 && pos.y <= 1342)return true;
    else return false;
    return false;
}
void Player::loadAllAnimations()
{
    _animDown = createAnimationFromSpriteSheet("move/st01.png",3, _downFrames,true);
    _animRight = createAnimationFromSpriteSheet("move/rig.png", 3, _rightFrames, true);
    _animUp = createAnimationFromSpriteSheet("move/end.png", 3, _upFrames, true);
    _animLeft = createAnimationFromSpriteSheet("move/lef.png", 3, _leftFrames, true);

    _animDownc = createAnimationFromSpriteSheet("move/cend.png", 3, _downFramesc, true);
    _animRightc = createAnimationFromSpriteSheet("move/cr01.png", 5, _rightFramesc, true);
    _animUpc = createAnimationFromSpriteSheet("move/cst1.png", 3, _upFramesc, true);
    _animLeftc = createAnimationFromSpriteSheet("move/cl.png", 5, _leftFramesc, true);
    //// 下
    //for (int i = 0; i < 4; i++) {
    //    if (i < 3)
    //        _downFrames.pushBack(SpriteFrame::create("Alex.png", Rect(i * 21, 0, 20, 42)));
    //    else
    //        _downFrames.pushBack(SpriteFrame::create("Alex.png", Rect(63, 0, 20, 42)));
    //}
    //_animDown = Animation::createWithSpriteFrames(_downFrames, 0.1f);
    //_animDown->retain();

    //// 右
    //for (int i = 0; i < 4; i++) {
    //    if (i < 3)
    //        _rightFrames.pushBack(SpriteFrame::create("Alex.png", Rect(i * 21, 46, 20, 42)));
    //    else
    //        _rightFrames.pushBack(SpriteFrame::create("Alex.png", Rect(63, 46, 20, 42)));
    //}
    //_animRight = Animation::createWithSpriteFrames(_rightFrames, 0.1f);
    //_animRight->retain();

    //// 上
    //for (int i = 0; i < 4; i++) {
    //    if (i < 3)
    //        _upFrames.pushBack(SpriteFrame::create("Alex.png", Rect(i * 21, 86, 20, 42)));
    //    else
    //        _upFrames.pushBack(SpriteFrame::create("Alex.png", Rect(63, 86, 20, 42)));
    //}
    //_animUp = Animation::createWithSpriteFrames(_upFrames, 0.1f);
    //_animUp->retain();

    //// 左
    //for (int i = 0; i < 4; i++) {
    //    if (i < 3)
    //        _leftFrames.pushBack(SpriteFrame::create("Alex.png", Rect(i * 21, 128, 20, 40)));
    //    else
    //        _leftFrames.pushBack(SpriteFrame::create("Alex.png", Rect(63, 128, 20, 40)));
    //}
    //_animLeft = Animation::createWithSpriteFrames(_leftFrames, 0.1f);
    //_animLeft->retain();
}
void Player::setMoveTree(bool is) {
    isTree = is;
}
void Player::setMoveDirection(Vec2 dir)
{

    _moveDir = dir;
    if (!dir.equals(Vec2::ZERO)) {
        _lastMoveDir = dir;
    }
    if (!dir.equals(Vec2::ZERO)) {
        _isMoving = true;
    }

}

void Player::updateMove(float dt)
{
    if (!_isMoving || _moveDir.equals(Vec2::ZERO)||isTree)
        return;

    _moveDir.normalize();
    Vec2 newPos = this->getPosition() + _moveDir * 300 * dt;

    // 只有位置合法才移动
    if (isPositionValid(newPos))
    {
        this->setPosition(newPos);
    }
}

void Player::playMoveAnimation()
{
    this->stopAllActions();

    if (!isTree) {
        // 正常走路
        if (_moveDir.y > 0)
            this->runAction(RepeatForever::create(Animate::create(_animUp)));
        else if (_moveDir.y < 0)
            this->runAction(RepeatForever::create(Animate::create(_animDown)));
        else if (_moveDir.x < 0)
            this->runAction(RepeatForever::create(Animate::create(_animLeft)));
        else if (_moveDir.x > 0)
            this->runAction(RepeatForever::create(Animate::create(_animRight)));
    }
    else {
        Vec2 dir = _lastMoveDir;

        if (dir.y > 0)
            this->runAction(RepeatForever::create(Animate::create(_animUpc)));
        else if (dir.y < 0)
            this->runAction(RepeatForever::create(Animate::create(_animDownc)));
        else if (dir.x < 0)
            this->runAction(RepeatForever::create(Animate::create(_animLeftc)));
        else if (dir.x > 0)
            this->runAction(RepeatForever::create(Animate::create(_animRightc)));
    }
}
void Player::stopAnimation()
{

    if (!isTree)
    {
        this->stopAllActions();
    }
    _isMoving = false;
    _moveDir = Vec2::ZERO;
}

void Player::setObstacles(int idex01)
{
    idex = idex01;
}

Animation* Player::createAnimationFromSpriteSheet(const std::string& path, int frameCount, Vector<SpriteFrame*>& frames, bool is)
{
    // 先清空之前的帧
    frames.clear();

    // 1. 加载整张精灵图，获取宽高
    auto texture = Director::getInstance()->getTextureCache()->addImage(path.c_str());
    if (!texture)
    {
        CCLOG("加载图片失败：%s", path.c_str());
        return nullptr;
    }

    Size texSize = texture->getContentSize();
    float frameWidth = texSize.width / frameCount;
    float frameHeight = texSize.height;

    // 2. 逐帧创建 SpriteFrame
    if (is) {

        for (int i = 0; i < frameCount; ++i)
        {
            Rect frameRect(i * frameWidth, 0, frameWidth, frameHeight);
            auto frame = SpriteFrame::createWithTexture(texture, frameRect);
            frames.pushBack(frame);
        }
    }
    else {
        for (int i = frameCount - 1; i >= 0; --i)
        {
            Rect frameRect(i * frameWidth - 1, 0, frameWidth + 1, frameHeight);
            auto frame = SpriteFrame::createWithTexture(texture, frameRect);
            frames.pushBack(frame);
        }
    }
    auto anim = Animation::createWithSpriteFrames(frames, 0.1f);
    anim->retain(); 

    return anim;
}