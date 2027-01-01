#include "epoller.h"

Epoller::Epoller(int maxEvent):EpFd(epoll_creat(512)),_events(maxEvent) {
    assert(EpFd>=0 && _events.size()>0);
}
Epoller::~Epoller() {
    close(EpFd);
}
bool Epoller::AddFd(int fd,uint32_t events) {
    if(fd<0)return false;
    struct epoll_event ev = {0};
    ev.events = event;
    ev.data.fd = fd;
    return 0 != epoll_ctl(EpFd,EPOLL_CTL_ADD,fd,&ev);

}
bool Epoller::ModFd(int fd,uint32_t events) {
    if(fd<0)return false;
    struct epoll_event ev = {0};
    ev.events = events;
    ev.data.fd = fd;
    return 0!= epoll_ctl(EpFd,EPOLL_CTL_MOD,fd,&ev);
    
}
bool Epoller::DelFd(int fd) {
    if(fd<0)return false;
    struct epoll_event ev = {0};
    return 0 != epoll_ctl(EpFd,EPOLL_CTL_DEL,fd,&ev);
}

int Epoller::GetEventFd(size_t i) const {
    assert(i<_events.size() && i>=0);
    return _events[i].data.fd;
}
int Epoller::wait(int timeoutMs) {
    return epoll_wait(EpFd,_events.data(),static_cast<int>(_events.size()),timeoutMs);
}
uint32_t Epoller::GetEvent(size_t i) const {
    assert(i<_events.size() && i>=0);
    return _events[i].events;
}

