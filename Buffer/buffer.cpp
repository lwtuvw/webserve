#include "buffer.h"

buffer::buffer(int initBufSize):buffer_(initBufSize),readPos_(0),writePos_(0) { }

size_t buffer::WriteableBytes() const {
    return buffer_.size() - writePos_;
}
size_t buffer::ReadableBytes() const {
    return writePos_ - readPos_;
}
size_t buffer::PrependableBytes() const {
    return readPos_;
}
const char* buffer::peek() const {
    return BeginPtr_() + readPos_;
}
void buffer::Retrieve(size_t len) {
    assert(len <= PrependableBytes());
    readPos_ += len;
}
void buffer::RetrieveUntil(const char* end) {
    assert(peek() <= end);
    Retrieve(end-peek());
}
void buffer::RetrieveAll() {
    bzero(buffer_.data(),buffer_.size());
    readPos_ = 0;
    writePos_ = 0;
}
std::string buffer::RetrieveAllToStr() {
    std::string str(peek(),ReadableBytes());
    RetrieveAll();
    return str;
}
const char* buffer::BeginWriteConst() const {
    return BeginPtr_() + writePos_;
}
char* buffer::BeginWrite() {
    return BeginPtr_() + writePos_;
}
void buffer::HasWritten(size_t len) {
    writePos_ += len;
}
void buffer::Append(const std::string& str) {
    Append(str.data(),str.size());
}
void buffer::Append(const void*data,size_t len) {
    assert(data);
    Append(static_cast<const char*>(data),len);

}
void buffer::Append(const char* str,size_t len) {
    assert(str);
    EnsureWriteable(len);
    std::copy(str,str+len,BeginWrite());
    HasWritten(len);
}
void buffer::Append(const buffer& buf) {
    Append(buf.peek(),buf.ReadableBytes());
}
void buffer::EnsureWriteable(size_t len) {
    if(WriteableBytes() < len) {
        MakeSpace_(len);
    }
    assert(WriteableBytes() >= len);
}
ssize_t buffer::ReadFd(int fd,int* saveErrno) {
    char buff[65535];
    struct iovec iov[2];
    const size_t writeable = WriteableBytes();
    iov[0].iov_base = BeginPtr_() + writePos_;
    iov[0].iov_len = writeable;
    iov[1].iov_base = buff;
    iov[1].iov_len = sizeof(buff);

    const ssize_t len = readv(fd,iov,2);
    
    if(len<0) {
        *saveErrno = errno;
    }else if(static_cast<size_t>(len) <= writeable) {
        writePos_ += len;
    }else {
        writePos_ =  buffer_.size();
        Append(buff,len-writeable);
    }
    return len;
}
ssize_t buffer::WriteFd(int fd,int* saveErrno) {
    size_t readsize = ReadableBytes();
    ssize_t len = write(fd,peek(),readsize);
    if (len < 0) {
        *saveErrno = errno;
        return len;
    }
    readPos_ += len;
    return len;
}
char* buffer::BeginPtr_() {
    return buffer_.data();
}
const char* buffer::BeginPtr_() const {
    return buffer_.data();
}
void buffer::MakeSpace_(size_t len) {
    if(WriteableBytes() + PrependableBytes() < len) {
        buffer_.resize(writePos_ + len + 1);
    }else {
        size_t readable = ReadableBytes();
        std::copy(BeginPtr_() + readPos_,BeginPtr_() + writePos_,BeginPtr_());
        readPos_ = 0;
        writePos_ = readPos_ + readable;
        assert(readable == ReadableBytes());

    }
}



