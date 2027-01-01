
#ifndef kqueH
#define kqueH

#include<sys/event.h>
#include<unistd.h>
#include<fcntl.h>
#include<errno.h>
#include<vector>
#include<assert.h> 

class kqueuer
{

public:
    explicit kqueuer(int MaxEvents = 1024);
    ~kqueuer();
    bool AddFd(int fd,uint32_t events);
    bool ModFd(int fd,uint32_t events);
    bool DelFd(int fd);
    int wait(int timeoutMs = -1);
    int GetEventFd(size_t i) const;
    uint32_t GetEvent(size_t i) const;


private:
    /* data */
    int kqFd;
    std::vector<struct kevent>events;
};

#endif


