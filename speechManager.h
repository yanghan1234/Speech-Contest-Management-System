#pragma once
#include <iostream>
using namespace std;
#include <vector>
#include <map>
#include "speaker.h"
#include <algorithm>
#include <deque>
#include <functional>
#include <numeric>
#include <fstream>

//设计演讲比赛的管理类
class SpeechManager{
    public:
        //构造函数
        SpeechManager();

        //展示菜单
        void show_Menu();

        //退出系统
        void exitSystem();

        //析构函数
        ~SpeechManager();

        //初始化容器和属性
        void initSpeech();

        //加一些成员属性
        //保存第一轮比赛选手编号的容器
        vector<int> firstLoop;

        //第一轮晋级的选手编号的容器
        vector<int> secondLoop;

        //最后胜利的前三名选手的编号容器
        vector<int> vVictory;

        //存放编号以及对应的具体的选手的容器
        map<int,Speaker> m_Speaker;

        //存放比赛轮数
        int m_Index;

        //初始化创建12名选手
        void createSpeaker();

        //开始比赛。比赛整个流程的控制函数
        void startSpeech();

        //抽签
        void speechDraw();

        //比赛
        void speechContest();

        //显示得分
        void showScore();

        //保存记录
        void saveRecord();

        //读取记录
        void loadRecord();

        //判断文件是否为空的标志
        bool fileIsEmpty;

        //存放往届记录的容器
        map<int,vector<string>> m_Record;

        //查看往届得分的流程
        void showRecord();

        //清空记录
        void clearRecord();



};