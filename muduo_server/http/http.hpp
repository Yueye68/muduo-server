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
        //读取文件内容
        static bool ReadFile();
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
