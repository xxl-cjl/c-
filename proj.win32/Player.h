#ifndef PLAYER_H
#define PLAYER_H

#include "cocos2d.h"
USING_NS_CC;

class Player : public Sprite
{
public:
    // 在 private: 下面加
    std::vector<cocos2d::Rect> obstacles;  //家的障碍物
    std::vector<cocos2d::Rect> obstacles1; //庄园的障碍物
    std::vector<cocos2d::Rect> obstacles2; //家的障碍物

    bool isPositionValid(cocos2d::Vec2 pos); // 判断位置是否合法

    // 创建角色
    static Player* create();

    // 初始化
    virtual bool init() override;

    // 方向控制
    void setMoveDirection(Vec2 dir);

    void setMoveTree(bool is);

    Vec2 getMoveDirection() const { return _moveDir; }

    // 每帧更新移动
    void updateMove(float dt);

    // 播放对应方向动画
    void playMoveAnimation();
    void stopAnimation();
    Vec2 _lastMoveDir; // 保存最后一次移动的方向
    void setObstacles(int idex);
    bool getIsTree() { return isTree; }
    // 移动开关
    void setMoving(bool isMoving) { _isMoving = isMoving; }
    bool isMoving() const { return _isMoving; }
    bool isTree = false;
    void isHome(bool is);
    bool changeHometofarm();
    bool changeTowntofarm();
    bool Sleep();
    bool changeFarmtotown();

    //获取动画动作：
    Animation* createAnimationFromSpriteSheet(const std::string& path, int frameCount, Vector<SpriteFrame*>& frames, bool is);
private:
    bool ishome = false;
    // 动画帧
    Vector<SpriteFrame*> _downFrames;
    Vector<SpriteFrame*> _rightFrames;
    Vector<SpriteFrame*> _upFrames;
    Vector<SpriteFrame*> _leftFrames;
    Vector<SpriteFrame*> _downFramesc;
    Vector<SpriteFrame*> _rightFramesc;
    Vector<SpriteFrame*> _upFramesc;
    Vector<SpriteFrame*> _leftFramesc;
    // 动画对象
    Animation* _animDown;
    Animation* _animRight;
    Animation* _animUp;
    Animation* _animLeft;
    Animation* _animDownc;
    Animation* _animRightc;
    Animation* _animUpc;
    Animation* _animLeftc;
    // 移动
    Vec2 _moveDir;
    bool _isMoving = false;
    int idex;
    

    // 预加载所有动画
    void loadAllAnimations();
};

#endif