#include "DialogueManager.h"

DialogueManager* DialogueManager::create()
{
    DialogueManager* ret = new DialogueManager();
    if (ret && ret->init())
    {
        ret->autorelease();
        return ret;
    }
    CC_SAFE_DELETE(ret);
    return nullptr;
}

bool DialogueManager::init()
{
    if (!Node::init())
        return false;

    auto visibleSize = Director::getInstance()->getVisibleSize();

    // 1. 对话框背景
    _dialogueBg = Sprite::create("UI/talk.png");
    _dialogueBg->setAnchorPoint(Vec2(0.5f, 0.0f));
    _dialogueBg->setPosition(Vec2(visibleSize.width / 2, 0));
    _dialogueBg->setVisible(false);
    this->addChild(_dialogueBg, 200);

    // 2. NPC头像
    _dialoguePortrait = Sprite::create("char/lsx.png");
    _dialoguePortrait->setAnchorPoint(Vec2(0.0f, 0.0f));
    _dialoguePortrait->setScale(4.0f);
    _dialoguePortrait->setPosition(Vec2(1070, 120));
    _dialoguePortrait->setVisible(false);
    _dialogueBg->addChild(_dialoguePortrait);

    // 3. 说话人名字
    _dialogueNameLabel = Label::createWithSystemFont("", "SimHei", 45);
    _dialogueNameLabel->setAnchorPoint(Vec2(0.0f, 0.0f));
    _dialogueNameLabel->setPosition(Vec2(1150, 45));
    _dialogueNameLabel->setVisible(false);
    _dialogueBg->addChild(_dialogueNameLabel);

    // 4. 对话文本
    _dialogueTextLabel = Label::createWithSystemFont("", "SimHei", 50);
    _dialogueTextLabel->setAnchorPoint(Vec2(0.0f, 1.0f));
    _dialogueTextLabel->setPosition(Vec2(30, 450));
    _dialogueTextLabel->setMaxLineWidth(visibleSize.width - 200);
    _dialogueTextLabel->setVisible(false);
    _dialogueBg->addChild(_dialogueTextLabel);

    // 翻页箭头
    _dialogueArrow = Sprite::create("UI/button04.png");
    _dialogueArrow->setAnchorPoint(Vec2(1.0f, 0.0f));
    _dialogueArrow->setPosition(Vec2(_dialogueBg->getContentSize().width - 20, 20));
    _dialogueArrow->setVisible(false);
    _dialogueBg->addChild(_dialogueArrow);

    // 初始化2个选项按钮
    const float btnStartX = 600;
    const float btnStartY = 60;
    const float btnGap = 320;
    for (int i = 0; i < 2; ++i)
    {
        Button* btn = Button::create("UI/Slot.png");
        btn->setAnchorPoint(Vec2(0, 0.5f));
        btn->setPosition({ btnStartX - i * btnGap, btnStartY });
        btn->setScale(1.5f);
        btn->setVisible(false);
        _dialogueBg->addChild(btn, 10);

        Label* btnLab = Label::createWithSystemFont("", "Arial", 18);
        btnLab->setTag(LABEL_TAG_OPTION_TEXT);
        btnLab->setPosition(btn->getContentSize() / 2);
        btn->addChild(btnLab);

        int idx = i;
        btn->addClickEventListener([this, idx](Ref*) {
            onSelectOption(idx);
            });

        _optionBtns.push_back(btn);
    }

    // 对话框点击监听
    auto touchListener = EventListenerTouchOneByOne::create();
    touchListener->setSwallowTouches(true);
    touchListener->onTouchBegan = [this](Touch* t, Event*) -> bool {
        Rect rect = _dialogueBg->getBoundingBox();
        if (rect.containsPoint(t->getLocation()))
        {
            this->onDialogueClick(nullptr);
            return true;
        }
        return false;
        };
    _eventDispatcher->addEventListenerWithSceneGraphPriority(touchListener, _dialogueBg);

    // 初始化内置所有对话组
    initAllDialogueBank();

    // 初始状态
    _isDialoguePlaying = false;
    _isTypingText = false;
    _isShowOption = false;
    _dialogueIndex = 0;

    return true;
}

// ====================== 批量对话配置 ======================
void DialogueManager::initAllDialogueBank()
{
    _dialogueBank.clear();

    // 第0号剧情：弦外音原版对话
    std::vector<DialogueLine> group0 = {
        {
            u8"弦外音",
            u8"哈喽，很高兴见到你!",
            "char/lsx.png",
            false,
            {}
        },
        {
            u8"弦外音",
            u8"要不要和我一起逛逛小镇？",
            "char/lsx.png",
           false,{}

        },
        {
            u8"弦外音",
            u8"太好了，这边请！",
            "char/lsx.png",
            false,
            {}
        },
        {
            u8"弦外音",
            u8"好吧，那下次再见啦。",
            "char/lsx.png",
            false,
            {}
        },
        {
            u8"弦外音",
            u8"再见！",
            "char/lsx.png",
            false,
            {}
        }
    };
    _dialogueBank.push_back(group0);

    // 第1号剧情：第二个NPC对话示例
    std::vector<DialogueLine> group1 = {
        {
            u8"村长",
            u8"年轻人，欢迎来到我们小镇。",
            "char/village_head.png",
            false,
            {}
        },
        {
            u8"村长",
            u8"需要我给你介绍一下镇子吗？",
            "char/village_head.png",
            true,
            {
                {u8"麻烦您了", 2},
                {u8"我先自己逛逛", 3}
            }
        }
    };
    _dialogueBank.push_back(group1);
}

bool DialogueManager::startDialogueById(int dialogueGroupIndex)
{
    if (_isDialoguePlaying)
    {
        CCLOG("对话正在播放，无法开启新剧情");
        return false;
    }
    if (dialogueGroupIndex < 0 || dialogueGroupIndex >= (int)_dialogueBank.size())
    {
        CCLOGERROR("对话下标越界，不存在第%d组剧情", dialogueGroupIndex);
        return false;
    }

    _currentDialogue = _dialogueBank[dialogueGroupIndex];
    _dialogueIndex = 0;
    _isDialoguePlaying = true;
    _dialogueBg->setVisible(true);

    for (auto btn : _optionBtns)
        btn->setVisible(false);
    _isShowOption = false;

    showDialogueLine();
    return true;
}

void DialogueManager::startDialogue(const std::vector<DialogueLine>& dialogueData)
{
    if (_isDialoguePlaying)
        return;

    _currentDialogue = dialogueData;
    _dialogueIndex = 0;
    _isDialoguePlaying = true;
    _dialogueBg->setVisible(true);

    for (auto btn : _optionBtns)
        btn->setVisible(false);
    _isShowOption = false;

    showDialogueLine();
}

std::string DialogueManager::autoWrapByCharCount(const std::string& src, int maxNum)
{
    std::string out;
    int count = 0;
    for (char ch : src)
    {
        out += ch;
        count++;
        if (count >= maxNum)
        {
            out += "\n";
            count = 0;
        }
    }
    return out;
}

void DialogueManager::onSelectOption(int optionIndex)
{
    for (auto btn : _optionBtns)
        btn->setVisible(false);
    _isShowOption = false;

    auto& curLine = _currentDialogue[_dialogueIndex];
    if (optionIndex < curLine.options.size())
    {
        _dialogueIndex = curLine.options[optionIndex].nextDialogueIndex;
        showDialogueLine();
    }
}

void DialogueManager::onDialogueClick(Ref* sender)
{
    if (!_isDialoguePlaying) return;

    if (_isTypingText)
    {
        _dialogueTextLabel->setString(_fullDialogueText);
        _typingCharIndex = (int)_fullDialogueText.size();
        _isTypingText = false;
        stopAllActions();

        const DialogueLine& curLine = _currentDialogue[_dialogueIndex];
        if (curLine.isQuestion)
        {
            _isShowOption = true;
            for (int i = 0; i < _optionBtns.size(); ++i)
            {
                if (i < (int)curLine.options.size())
                {
                    _optionBtns[i]->setVisible(true);
                    Label* lab = (Label*)_optionBtns[i]->getChildByTag(LABEL_TAG_OPTION_TEXT);
                    lab->setString(curLine.options[i].optionText);
                }
                else
                {
                    _optionBtns[i]->setVisible(false);
                }
            }
        }
        else
        {
            if (_dialogueIndex < (int)_currentDialogue.size() - 1)
                _dialogueArrow->setVisible(true);
        }
        return;
    }

    if (!_isShowOption)
    {
        _dialogueIndex++;
        showDialogueLine();
    }
}

void DialogueManager::showDialogueLine()
{
    if (_dialogueIndex >= (int)_currentDialogue.size())
    {
        endDialogue();
        return;
    }

    const DialogueLine& line = _currentDialogue[_dialogueIndex];

    _dialoguePortrait->setTexture(line.portraitPath);
    _dialogueNameLabel->setString(line.speakerName);
    _dialoguePortrait->setVisible(true);
    _dialogueNameLabel->setVisible(true);

    _fullDialogueText = autoWrapByCharCount(line.text, MAX_CHAR_PER_LINE);
    _typingCharIndex = 0;
    _isTypingText = true;
    _dialogueTextLabel->setString("");
    _dialogueTextLabel->setVisible(true);
    _dialogueArrow->setVisible(false);

    stopAllActions();

    runAction(RepeatForever::create(Sequence::create(
        DelayTime::create(TYPING_DELAY),
        CallFunc::create([this]() {
            if (_typingCharIndex < (int)_fullDialogueText.size())
            {
                _dialogueTextLabel->setString(_fullDialogueText.substr(0, _typingCharIndex + 1));
                _typingCharIndex++;
            }
            else
            {
                _isTypingText = false;
                stopAllActions();

                const DialogueLine& curLine = _currentDialogue[_dialogueIndex];
                if (curLine.isQuestion)
                {
                    _isShowOption = true;
                    for (int i = 0; i < _optionBtns.size(); ++i)
                    {
                        if (i < (int)curLine.options.size())
                        {
                            _optionBtns[i]->setVisible(true);
                            Label* lab = (Label*)_optionBtns[i]->getChildByTag(LABEL_TAG_OPTION_TEXT);
                            lab->setString(curLine.options[i].optionText);
                        }
                        else
                        {
                            _optionBtns[i]->setVisible(false);
                        }
                    }
                }
                else
                {
                    if (_dialogueIndex < (int)_currentDialogue.size() - 1)
                        _dialogueArrow->setVisible(true);
                }
            }
            }),
        nullptr
    )));
}

void DialogueManager::endDialogue()
{
    _isDialoguePlaying = false;
    _dialogueBg->setVisible(false);
    stopAllActions();

    for (auto btn : _optionBtns)
        btn->setVisible(false);
    _isShowOption = false;

    CCLOG("对话系统：对话结束");
}