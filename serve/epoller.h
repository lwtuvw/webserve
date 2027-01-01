#include<sys/epoll.h>
#include<unistd.h>
#include<fcntl.h>
#include<assert.h>
#include<errno.h>
#include<vector>

class Epoller {
    public:
        explicit Epoller(int maxEvent);
        ~Epoller();
        bool AddFd(int fd,uint32_t events);
        bool ModFd(int fd,uint32_t events);
        bool DelFd(int fd);
        int GetEventFd(size_t i) const;
        int wait(int timeoutMs = -1);
        uint32_t GetEvent(size_t i) const;
        



    private:
        int EpFd;
        
        std::vector<struct epoll_event>_events;

}