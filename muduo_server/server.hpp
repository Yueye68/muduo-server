#include <iostream>
#include <vector>
#include <cstring>
#include <string>
#include <cassert>
#include <cstdio>
#include <ctime>

#define INF 0
#define DBG 1
#define ERR 2
#define LOG_LEVEL DBG

#define LOG(level, format, ...) do {                                                    \
    if (level < LOG_LEVEL) break;                                                       \
    time_t t = time(NULL);                                                              \
    struct tm *ltm = localtime(&t);                                                     \
    char tmp[32] = {0};                                                                 \
    strftime(tmp, 31, "%H:%M:%S", ltm);                                                 \
    fprintf(stdout, "[%s %s:%d]" format "\n", tmp, __FILE__, __LINE__, ##__VA_ARGS__);  \
}while(0)

#define INF_LOG(format, ...) LOG(INF, format, ##__VA_ARGS__)
#define DBG_LOG(format, ...) LOG(DBG, format, ##__VA_ARGS__)
#define ERR_LOG(format, ...) LOG(ERR, format, ##__VA_ARGS__)

#define BUFFER_DEFAULT_SIZE 1024
class Buffer {
    private:
        std::vector<char> _buffer;  //使用vector进行内存空间管理
        uint64_t _read_idx;         //读偏移
        uint64_t _write_idx;        //写偏移  
    private:
        //写入数据
        void Write(const void *data, uint64_t len) {
            //1.保证有足够空间，2.拷贝数据进去
            EnsureWriteSpace(len);
            const char *d = (const char *)data;
            std::copy(d, d + len, WritePosition());
        }
        void WriteString(const std::string &data) {
            Write(data.c_str(), data.size());
        }
        void WriteBuffer(const Buffer &data) {
            Write(data.ReadPosition(), data.ReadAbleSize());
        }
        //读取数据
        void Read(void *buf, uint64_t len) {
            //要求要获取的数据大小必须小于等于可读数据大小
            assert(len <= ReadAbleSize());
            std::copy(ReadPosition(), ReadPosition() + len, (char*)buf);
        }
        std::string ReadAsString(uint64_t len) {
            //要求要获取的数据大小必须小于可读数据大小
            assert(len <= ReadAbleSize());
            std::string str;
            str.resize(len);
            Read(&str[0], len);  //str.c_str() 返回的是const char *指针不能转为void *可写指针
            return str;
        }
        std::string GetLine() {
            char *pos = FindCRLF();
            if (pos == NULL) {
                return "";
            }
            //+1是为了把换行符页取出来
            return ReadAsString(pos - ReadPosition() + 1);
        }
    public:
        Buffer() : _read_idx(0), _write_idx(0), _buffer(BUFFER_DEFAULT_SIZE) {}
        char *Begin() { return &*_buffer.begin(); }
        const char *Begin() const { return &*_buffer.begin(); }
        //获取当前写入起始地址，_buffer空间起始地址，加上写偏移量
        char *WritePosition() { return Begin() + _write_idx; }
        //获取当前读取起始地址
        char *ReadPosition() { return Begin() + _read_idx; }
        const char *ReadPosition() const { return Begin() + _read_idx; }
        //获取缓冲区末尾空闲空间大小--写偏移之后的空闲空间，总体空间大小减去写偏移
        uint64_t TailIdleSize() { return _buffer.size() - _write_idx; }
        //获取缓冲区起始空闲空间大小--读偏移之前的空闲空间
        uint64_t HeadIdleSize() { return _read_idx;}
        //获取可读数据大小 = 写偏移 - 读偏移
        uint64_t ReadAbleSize() { return _write_idx - _read_idx; }
        uint64_t ReadAbleSize() const { return _write_idx - _read_idx; }
        //将读偏移向后移动
        void MoveReadOffset(uint64_t len) {
            //向后移动的大小，必须小于可读数据大小
            assert(len <= ReadAbleSize());
            _read_idx += len;
        }
        //将写偏移向后移动
        void MoveWriteOffset(uint64_t len) {
            //向后移动大小，必须小于当前后边的空闲空间大小
            assert(len <= TailIdleSize());
            _write_idx += len;
        }
        //确保可写空间足够（整体空闲空间够了就移动数据，否则就扩容）
        void EnsureWriteSpace(uint64_t len) {
            //如果末尾空闲空间大小足够，直接返回
            if (TailIdleSize() >= len) { return; }
            //末尾空闲空间不够，则判断加上起始位置的空闲空间大小是否足够，够了就将数据移动到起始位置
            if (len <= TailIdleSize() + HeadIdleSize()) {
                //将数据移动到起始位置
                uint64_t rsz = ReadAbleSize();  //把当前数据大小先保存起来
                std::copy(ReadPosition(), ReadPosition() + rsz, Begin());//把可读数据拷贝到起始位置
                _read_idx = 0;      //将读偏移归0
                _write_idx = rsz;   //将写位置置为可读数据大小，因为当前的可读数据大小就是写偏移量
            }else {
                //总体空间不够，则需要扩容，不移动数据，直接给写偏移之后扩容足够空间即可
                _buffer.resize(_write_idx + len);
            }
        }
        void WriteAndPush(const void *data, uint64_t len) {
            Write(data, len);
            MoveWriteOffset(len);
        }
        void WriteStringAndPush(const std::string &data) {
            WriteString(data);
            MoveWriteOffset(data.size());
        }
        void WriteBufferAndPush(const Buffer &data) {
            WriteBuffer(data);
            MoveWriteOffset(data.ReadAbleSize());
        }
        void ReadAndPop(void *buf, uint64_t len) {
            Read(buf, len);
            MoveReadOffset(len);
        }
        std::string ReadAsStringAndPop(uint64_t len) {
            std::string str = ReadAsString(len);
            MoveReadOffset(len);
            return str;
        }
        char *FindCRLF() {
            void *res = memchr(ReadPosition(), '\n', ReadAbleSize());
            return (char*)res;
        }
        const char *FindCRLF() const {
            const char *res = (const char *)memchr(ReadPosition(), '\n', ReadAbleSize());
            return res;
        }
        std::string GetLineAndPop() {
            std::string str = GetLine();
            MoveReadOffset(str.size());
            return str;
        }
        //清空缓冲区
        void Clear() {
            //只需要将偏移量归0即可
            _read_idx = 0;
            _write_idx = 0;
        }
};