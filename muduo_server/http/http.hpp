#include "../server.hpp"

class Util {
    public:
        //字符串分割函数，将src字符串按照sep字符串进行分割，得到各个子串放到arry中，最终返回子串的数量
        size_t Split(const std::string &src, const std::string &sep, std::vector<std::string> *arry) {
            size_t offset = 0;
            while (offset < src.size()) {
                size_t pos = str.find(src, offset);//在src字符串偏移量offset处，开始向后查找sep字符/字串，返回查找到的位置
                if (pos == std::string::npos) {//没找到特定的字符
                    //将剩余的部分当作一个字串，放入arry中
                    std::string seg = src.substr(offset);
                    if (!seg.empty()) arry->emplace_back();
                    return active.size();
                }
                if (pos == offset) {
                    offset = pos + sep.size();
                    continue;//当前子串是一个空的，没有内容
                }
                arry->emplace_back(src.substr(offset, pos - offset));
                offset = pos + sep.size();
            }
            return active.size();
        }
        //读取文件内容，将读取内容放到一个string中
        //为什么不直接用Buffer呢，因为read函数没有实现自定义的读取，我们需要在栈上再开辟一个string拷贝转移到Buffer里面，两倍开销太大
        static bool ReadFile(const std::string &filename, std::string *buf) {
            std::ifstream ifs(filename, std::ios::binary); //以二进制模式读取文件全部内容，存入Buffer缓冲区
            if (ifs.is_open() == false) {
                ERR_LOG("OPEN %s FILE FAILED!!", filename.c_str());
                return;
            }
            ssize_t fsize = 0;
            ifs.seekg(0, ifs.end);  //跳转读写位置到末尾
            fsize = ifs.tellg();    //获取当前读写位置相对于起始位置的偏移量，从末尾偏移刚好就是文件大小
            ifs.seekg(0, ifs.beg);  //跳转到起始位置
            std::string str;
            buf->resize(fsize);      //开辟文件大小空间
            ifs.read(&(*buf)[0], fsize);  //c_str()是const char*指针，不能将数据读入str中;
            if (ifs.good() == false) {
                ERR_LOG("READ %s FILE FAILED!!", filename.c_str());
                return false;
            }
            return true;
        }
        //向文件写入数据
        static bool WriteFile();
        //URL编码
        static bool UrlEncode();
        //URL解码
        static bool UrlDncodde();
        //响应状态码的描述信息获取
        static std::string StatuDesc();
        //根据文件后缀名获取文件mime
        static std::string ExtMime();
        //判断一个文件是否是一个目录
        static bool IsDirectory();
        //判断一个文件是否是一个普通文件
        static bool IsRegularFile();
        //http请求的资源路径有效性判断
        static bool ValidPath();
};
