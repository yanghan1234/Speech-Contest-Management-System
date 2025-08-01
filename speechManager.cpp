#include "speechManager.h"
#include <string>

//构造函数
SpeechManager::SpeechManager()
{
    //初始化容器和属性
    this->initSpeech();
    //创建12名选手
    this->createSpeaker();
    //加载往届的比赛记录
    this->loadRecord();
}

//菜单展示
void SpeechManager::show_Menu()
{
    cout<<"*******************************************"<<endl;
    cout<<"*************** 欢迎参加演讲比赛  ************"<<endl;
    cout<<"**************  1.开始演讲比赛   ************"<<endl;
    cout<<"**************  2.查看往届记录   ************"<<endl;
    cout<<"**************  3.清空比赛记录   ************"<<endl;
    cout<<"**************  4.退出比赛程序   ************"<<endl;
    cout<<"*******************************************"<<endl;
    cout<<endl;
}

void SpeechManager::exitSystem()
{
    cout<<"欢迎下次使用"<<endl;
    system("pause");
    exit(0);
}

void SpeechManager::initSpeech()
{
    //容器都置空
    this->firstLoop.clear();
    this->secondLoop.clear();
    this->vVictory.clear();
    this->m_Speaker.clear();

    //初始化比赛轮数
    m_Index=1;

    //初始化记录容器
    this->m_Record.clear();
}

void SpeechManager::createSpeaker(){
    string nameSeed="ABCDEFGHIJKL";
    for(auto i=0;i!=nameSeed.size();i++)
    {
        string name="选手";
        name+=nameSeed[i];
        //创建了具体的选手
        Speaker sp;
        sp.m_Name=name;
        for(auto j=0;j<2;j++)
        {
            sp.m_Score[j]=0;
        }
        //创建选手的编号，并且放到firstloop容器中
        this->firstLoop.push_back(i+10001);
        //选手编号以及对应选手。放入到map容器中
        this->m_Speaker.insert(make_pair(i+10001,sp));

    }

}

//开始比赛. 比赛整个流程的控制函数
void SpeechManager::startSpeech()
{
    //第一轮开始比赛
    //1.抽签
    this->speechDraw();
    //2.比赛
    this->speechContest();

    //3.显示晋级结果
    this->showScore();

    //第二轮开始比赛
    this->m_Index++;
    //1.抽签
    this->speechDraw();
    //2.比赛
    this->speechContest();
    //3.显示最终晋级结果
    this->showScore();
    //保存分数到文件中
    this->saveRecord();

    //重置这个比赛并且获取记录
    //初始化容器和属性
    this->initSpeech();
    //创建12名选手
    this->createSpeaker();
    //加载往届的比赛记录
    this->loadRecord();


    cout<<"本届比赛完毕"<<"\n";
    system("read -p '按回车继续...' var");
    system("cls");



}
//抽签
void SpeechManager::speechDraw()
{
    cout<<"第 "<<this->m_Index<<" 轮选手正在抽签"<<"\n";
    cout<<"----------------------------";
    cout<<"抽签后演讲的顺序如下 "<<endl;

    if(this->m_Index==1)
    {
        //第一轮比赛
        random_shuffle(firstLoop.begin(),firstLoop.end());
        for(auto it1=firstLoop.begin();it1!=firstLoop.end();it1++)
        {
            cout<<(*it1)<<" ";
        }
        cout<<endl;
    }
    else{
        //第二轮比赛
        random_shuffle(secondLoop.begin(),secondLoop.end());
        for(auto it2=secondLoop.begin();it2!=secondLoop.end();it2++)
        {
            cout<<(*it2)<<" ";
        }
        cout<<endl;
    }
    cout<<"--------------------------------------------------------------------------";
    system("read -p '按回车继续...' var");
    cout<<endl;
}
void SpeechManager::speechContest()
{
    cout<<"------------ 第 "<<this->m_Index<<" 轮比赛正式开始 --------------"<<"\n";

    //准备一个临时的容器去存放小组的成绩
    multimap<double,int,greater<double>> groupScore;
    int num=0;//用于统计记录人员个数 6人为一组

    vector<int> v_Src;//比赛的选手的容器

    if(this->m_Index==1)
    {
        v_Src=firstLoop;
    }else{
        v_Src=secondLoop;
    }
    //遍历所有的选手来进行比赛
    for(auto it=v_Src.begin();it!=v_Src.end();it++)
    {
        num++;
        //评委打分
        deque<double> d;
        for(int i=0;i<10;i++)
        {
            double score=(rand()%401+600)/10.f; //600~1000
            //cout<<score<<" ";
            d.push_back(score);
        }
        //cout<<endl;
        sort(d.begin(),d.end(),greater<double>());
        d.pop_back();
        d.pop_front();
        double sum=accumulate(d.begin(),d.end(),0);
        double avg=sum/(double)d.size();  //平均分

        //打印平均分
        //cout<<"编号： "<<(*it)<<" 姓名： "<<m_Speaker[*it].m_Name<<"\n"<<" 获取平均分： "<<avg<<endl;

        //将平均分放到map容器里
        this->m_Speaker[*it].m_Score[this->m_Index-1]=avg;

        //将打分的数据全部都放到临时小组的容器中
        groupScore.insert(make_pair(avg,*it));//key值是得分，value是人员的编号

        //每六人取前三名
        if(num%6==0)
        {
            cout<<"第"<<num/6<<"小组比赛名次： "<<endl;
            for(multimap<double,int,greater<double>>::iterator it=groupScore.begin();it!=groupScore.end();it++)
            {
                cout<<"编号： "<<it->second<<" 姓名： "<<this->m_Speaker[it->second].m_Name<<" 成绩："<<m_Speaker[it->second].m_Score[this->m_Index-1]<<endl;
            }
            //取走前三名
            int count=0;
            for(multimap<double,int,greater<double>>::iterator it=groupScore.begin();it!=groupScore.end()&&count<3;it++,count++)
            {
                if(this->m_Index==1)
                {
                    secondLoop.push_back((*it).second);
                }
                else{
                    vVictory.push_back((*it).second);
                }
            }
            //小组的容器要清空掉
            groupScore.clear();
        }
    }
    cout<<"------------ 第 "<<this->m_Index<<" 轮完毕 --------------"<<"\n";
    system("read -p '按回车继续...' var");
    cout<<endl;

}
void SpeechManager::showScore()
{
    cout<<"------------ 第 "<<this->m_Index<<" 轮晋级的选手信息如下： --------------"<<"\n";
    vector<int>v;
    if(this->m_Index==1)
    {
        v=secondLoop;
    }
    else{
        v=secondLoop;
    }
    for(auto it=v.begin();it!=v.end();it++)
    {
        cout<<"选手编号： "<<*it<<" 姓名： "<<this->m_Speaker[*it].m_Name<<" 得分： "<<this->m_Speaker[*it].m_Score[this->m_Index-1]<<"\n";

    }
    cout<<endl;
    system("read -p '按回车继续...' var");
    system("cls");
    this->show_Menu();
}

//保存分数
void SpeechManager::saveRecord()
{
    ofstream ofs;
    ofs.open("speech.csv",ios::out | ios::app);//用追加的方式写文件
    //将每个选手的数据写入到文件中
    for(auto it=vVictory.begin();it!=vVictory.end();it++)
    {
        ofs<<*it<<","<<this->m_Speaker[*it].m_Score[1]<<",";
    }
    ofs<<endl;
    //关闭
    ofs.close();
    cout<<"记录已经保存"<<endl;

    //有记录了，文件不为空
    this->fileIsEmpty=false;

}

//读取记录
void SpeechManager::loadRecord()
{
    //读文件
    ifstream ifs("speech.csv",ios::in);
    if(!ifs.is_open())
    {
        this->fileIsEmpty=true;
        //cout<<"文件不存在"<<endl;
        ifs.close();
        return;
    }

    //文件清空的情况
    char ch;
    ifs>>ch;
    if(ifs.eof())
    {
        this->fileIsEmpty=true;
        //cout<<"文件为空"<<endl;
        ifs.close();
        return;
    }
    //文件不为空
    this->fileIsEmpty=false;
    ifs.putback(ch);//讲上面读取的单个字符串放回来

    string data;
    int index=0;
    while(ifs>>data)
    {
        //cout<<data<<"\n";
        //10002,86.675,10009,81.3,10007,78.55

        vector<string> v;//存放6个string字符串

        int pos=-1;   //查到”，“位置的变量
        int start=0;

        while(true)
        {
            pos=data.find(",",start);
            if(pos==-1)
            {
                //没有找到的情况
                break;
            }
            string temp=data.substr(start,pos-start);
            //cout<<temp<<"\n";
            v.push_back(temp);
            start=pos+1;
        }
        this->m_Record.insert(make_pair(index,v));
        index++;
    }
    ifs.close();
    // for(auto it=this->m_Record.begin();it!=this->m_Record.end();it++)
    // {
    //     cout<<it->first<<"冠军的编号： "<<it->second[0]<<"分数： "<<it->second[1]<<endl;
    // }
}

//显示往届得分
void SpeechManager::showRecord()
{
    if(this->fileIsEmpty)
    {
        cout<<"文件不存在，或记录为空！"<<endl;
    }
    else{
        for(int i=0;i<this->m_Record.size();i++)
        {
            cout<<"第"<<i+1<<"届"
            <<"冠军编号： "<<this->m_Record[i][0]<<"得分： "<<this->m_Record[i][1]<<" "
            <<"亚军编号： "<<this->m_Record[i][2]<<"得分： "<<this->m_Record[i][3]<<" "
            <<"季军编号： "<<this->m_Record[i][4]<<"得分： "<<this->m_Record[i][5]<<endl;
        }

    }

    system("read -p '按回车继续...' var");
    system("cls");

}

void SpeechManager::clearRecord()
{
    cout<<"确认清空？"<<endl;
    cout<<"1.确认"<<endl;
    cout<<"2.返回"<<endl;


    int select=0;
    cin>>select;
    if(select==1)
    {
        //打开 ios：：trunc 如果存在删除文件并重新创建
        ofstream ofs("speech.csv",ios::trunc);
        ofs.close();

        //初始化成员属性
        this->initSpeech();

        //创建选手
        this->createSpeaker();

        //获取往届记录
        this->loadRecord();

        cout<<"清空成功！"<<endl;
    }

    system("read -p '按回车继续...' var");
    system("cls");
}


//析构函数
SpeechManager::~SpeechManager(){

}