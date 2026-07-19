#include <iostream>
#include <vector>

class Buffer {
    private:
        std::vector<char> _buffer;  //使用vector进行内存空间管理
        uint64_t _read_idx;         //读偏移
        uint64_t _write_idx;        //写偏移  
    public:
        //获取当前写入起始地址
        void *WritePosition();
        //获取当前读取起始地址
        void *ReadPosition();
        //获取缓冲区末尾空闲空间大小--写偏移之后的空闲空间
        uint64_t TailIdleSiaze();
        //获取缓冲区起始空闲空间大小--读偏移之前的空闲空间
        uint64_t HeadIdleSiaze();
        //获取可读数据大小
        uint64_t ReadAbleSize();
        //将读偏移向后移动
        void MoveReadOffset(uint64_t len);
        //将写偏移向后移动
        void MoveWriteOffset(uint64_t len);
        //确保可写空间足够（整体空闲空间够了就移动数据，否则就扩容）
        void EnsureWriteSpace(uint64_t len);
        //写入数据
        void Write(void *data, uint64_t len);
        //读取数据
        void Read(void *buf, uint64_t len);
        //清空缓冲区
        void Clear();
};