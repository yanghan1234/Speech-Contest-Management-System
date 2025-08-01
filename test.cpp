#include <iostream>
#include <vector>
#include <memory>
#include <string>


class AA{
    public:
        
        AA(){
            std::cout<<"调用构造函数AA()。\n";
        }
        AA(const std::string &name):m_Name(name){
            std::cout<<"调用构造函数AA"<<m_Name<<"\n";
        }
        ~AA(){
            std::cout<<"调用了析构函数~AA"<<m_Name<<"\n";
        }
        std::string m_Name;
        std::weak_ptr<BB> m_p;
};

class BB{
    public:
        
        BB(){
            std::cout<<"调用构造函数BB()。\n";
        }
        BB(const std::string &name):m_Name(name){
            std::cout<<"调用构造函数BB"<<m_Name<<"\n";
        }
        ~BB(){
            std::cout<<"调用了析构函数~BB"<<m_Name<<"\n";
        }
        std::string m_Name;
        std::weak_ptr<AA> m_p;

};

int main()
{
    std::shared_ptr<AA> pa=std::make_shared<AA>("西施a");
    
    //然后用一个语句块
    {
        std::shared_ptr<BB> pb=std::make_shared<BB>("西施b");
        pa->m_p=pb;
        pb->m_p=pa;
        std::shared_ptr<BB> pp=pa->m_p.lock();
        if(pp==nullptr)
        {
            std::cout<<"语句块内部：pa->m_p已过期\n";
        }
        else{
            std::cout<<"语句块内部：pa->m_p.lock()->m_name="<<pa->m_p.lock()->m_Name<<"\n";
        }

        if(pa->m_p.expired()==true)
        {
            std::cout<<"语句块内部：pa->m_p已过期。\n";
        }
        else{
            std::cout<<"语句块内部：pa->m_p.lock()->m_name"<<pa->m_p.lock()->m_Name<<"\n";
        }
    }
}