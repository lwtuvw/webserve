#include "kqueuer.h"
#include <stdexcept>

kqueuer::kqueuer(int MaxEvents)
{
    kqFd = kqueue();
    if (kqFd < 0)
        throw std::runtime_error("kqueue create failed");
    events.resize(MaxEvents);
}

kqueuer::~kqueuer()
{
    close(kqFd);
}

bool kqueuer::AddFd(int fd, uint32_t events)
{
    std::vector<struct kevent> ch;
    if (events & 1) // 代表读，你可以自己定义掩码
    {
        struct kevent e;
        EV_SET(&e, fd, EVFILT_READ, EV_ADD | EV_ENABLE, 0, 0, nullptr);
        ch.push_back(e);
    }
    if (events & 2) // 代表写
    {
        struct kevent e;
        EV_SET(&e, fd, EVFILT_WRITE, EV_ADD | EV_ENABLE, 0, 0, nullptr);
        ch.push_back(e);
    }
    if (ch.empty()) return true;

    int ret = kevent(kqFd, ch.data(), (int)ch.size(), nullptr, 0, nullptr);
    return ret != -1;
}

bool kqueuer::DelFd(int fd)
{
    struct kevent evs[2];
    EV_SET(&evs[0], fd, EVFILT_READ, EV_DELETE, 0, 0, nullptr);
    EV_SET(&evs[1], fd, EVFILT_WRITE, EV_DELETE, 0, 0, nullptr);
    return kevent(kqFd, evs, 2, nullptr, 0, nullptr) != -1;
}

// 简单版 Mod：先删再加
bool kqueuer::ModFd(int fd, uint32_t events)
{
    if (!DelFd(fd)) return false;
    return AddFd(fd, events);
}

int kqueuer::wait(int timeoutMs)
{
    struct timespec ts{};
    struct timespec *tp = nullptr;
    if (timeoutMs >= 0)
    {
        ts.tv_sec = timeoutMs / 1000;
        ts.tv_nsec = (timeoutMs % 1000) * 1000000;
        tp = &ts;
    }
    return kevent(kqFd, nullptr, 0, events.data(), (int)events.size(), tp);
}

int kqueuer::GetEventFd(size_t i) const
{
    return (int)events[i].ident;
}

uint32_t kqueuer::GetEvent(size_t i) const
{
    if (events[i].filter == EVFILT_READ) return 1;
    if (events[i].filter == EVFILT_WRITE) return 2;
    return 0;
}
