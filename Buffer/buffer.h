#ifndef BufferH
#define BufferH
#include<unistd.h>
#include<cstring>
#include<sys/uio.h>
#include<iostream>
#include<vector>
#include<atomic>
#include<assert.h>
class buffer
{
private:
    char* BeginPtr_();
    const char* BeginPtr_() const;
    void MakeSpace_(size_t len);

    std::vector<char>buffer_;
    std::atomic<std::size_t>readPos_;
    std::atomic<std::size_t>writePos_;

    
public:
    buffer(int initBufferSize = 1024);
    ~buffer();

    size_t ReadableBytes() const;
    size_t WriteableBytes() const;
    size_t PrependableBytes() const;

    const char* peek() const;
    void EnsureWriteable(size_t len);
    void HasWritten(size_t len);

    void Retrieve(size_t len);
    void RetrieveUntil(const char* end);

    void RetrieveAll();
    std::string RetrieveAllToStr();

    const char* BeginWriteConst() const;
    char* BeginWrite();

    void Append(const std::string &str);
    void Append(const char* str,size_t len);
    void Append(const void* data,size_t len);
    void Append(const buffer& buff);

    ssize_t ReadFd(int fd,int* Errno);
    ssize_t WriteFd(int fd,int* Errno);
};





#endif 