#include <iostream>
#include <typeinfo>

class Any {
    private:
        class holder {
            public:
                virtual ~holder() = 0;
                virtual std::type_info type() = 0;
                virtual holder *clone() = 0;
        };
        template <class T>
        class placeholder : public holder {
            public:
                placeholder(const T &val) : _val(val) {}
                virtual ~holder() {}
                virtual std::type_info type() { return typeid(T); }  //获取子类对象保存的数据类型
                virtual holder *clone() { new placeholder(_val); }        //针对当前的对象自身，克隆出一个新的子类对象  
            public:
                T _val;
        };
        holder *_content;
    public:
        Any() {}
        template <class T>
        Any(const T &val) : _content(new placeholder(vel)) {}
        Any(const Any &other) {}
        ~Any() {}

        template <class T>
        T *get() {}       //返回子类对象保存的数据的指针                   
        template <class T>
        Any& operator=(const T &val) {}   //赋值运算符的重载函数
        Any& operator=(const Any &other) {}  
};