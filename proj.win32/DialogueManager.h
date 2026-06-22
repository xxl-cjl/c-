#ifndef DIALOGUE_MANAGER_H
#define DIALOGUE_MANAGER_H

#include "cocos2d.h"
#include "ui/CocosGUI.h"
#include <vector>
#include <string>

USING_NS_CC;
using namespace ui;

// 单条选项结构体
struct DialogueOption
{
    std::string optionText;
    int nextDialogueIndex;
};

// 单行对话结构体
struct DialogueLine
{
    std::string speakerName;
    std::string text;
    std::string portraitPath;
    bool isQuestion;
    std::vector<DialogueOption> options;
};

class DialogueManager : public Node
{
public:
    static DialogueManager* create();
    virtual bool init() override;

    // 【核心接口】传入对话组下标，直接启动内置好的对应剧情
    bool startDialogueById(int dialogueGroupIndex);

    // 外部依然支持手动传入自定义对话数组（保留兼容）
    void startDialogue(const std::vector<DialogueLine>& dialogueData);

    // 强制终止对话
    void endDialogue();
    bool isDialoguePlaying() const { return _isDialoguePlaying; }

private:
    // UI控件
    Sprite* _dialogueBg = nullptr;
    Sprite* _dialoguePortrait = nullptr;
    Label* _dialogueNameLabel = nullptr;
    Label* _dialogueTextLabel = nullptr;
    Sprite* _dialogueArrow = nullptr;
    std::vector<Button*> _optionBtns;

    // 二维对话库：多套对话存在类内部
    std::vector<std::vector<DialogueLine>> _dialogueBank;

    std::vector<DialogueLine> _currentDialogue;
    std::string _fullDialogueText;

    // 状态标记
    int _dialogueIndex = 0;
    int _typingCharIndex = 0;
    bool _isDialoguePlaying = false;
    bool _isTypingText = false;
    bool _isShowOption = false;

    // 常量配置
    const int MAX_CHAR_PER_LINE = 45;
    const float TYPING_DELAY = 0.05f;
    const int LABEL_TAG_OPTION_TEXT = 888;

private:
    // 内部初始化所有预设对话
    void initAllDialogueBank();

    std::string autoWrapByCharCount(const std::string& src, int maxNum);
    void onSelectOption(int optionIndex);
    void showDialogueLine();
    void onDialogueClick(Ref* sender);
};

#endif // DIALOGUE_MANAGER_H