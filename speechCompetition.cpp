#include <iostream>
using namespace std;
#include "speechManager.h"
#include <ctime>

int main()
{
    //添加随机数的种子
    srand((unsigned int)time(NULL));

    //创建管理类的对象
    SpeechManager sm;

    int choice=0;//用于存储用户的输入

    while(true)
    {
        sm.show_Menu();
        cout<<"请输入您的选择： "<<endl;
        cin>>choice;

        switch(choice)
        {
            case 1://开始比赛
                sm.startSpeech();
                break;
            case 2://查看往届比赛记录
                sm.showRecord();
                break;
            case 3://清空比赛记录
                break;
            case 0://退出系统
                sm.exitSystem();
                break;

            default://按其他的任意按键都是清屏
                system("clear");
                break;
        }

    }
    
}