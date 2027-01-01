#include"sqlconnpool.h"

using namespace std;

SqlConnPool::SqlConnPool() {
    userCount_ = 0;
    freeCount_ = 0;
}

SqlConnPool* SqlConnPool::Instance() {
    static SqlConnPool connPool();
    return &connPool;
}

void SqlConnPool::Init(const char* host, int port,
            const char* user,const char* pwd, const char* dbName,
            int connSize = 10) {
        assert(connSize > 0);
        for(int i = 0;i<connSize;++i) {
            MYSQL* sql = nullptr;
            sql = mysql_init(sql);
            if(!sql) {
                LOG_ERROR("MySql init error!");
                assert(sql);
            }
            sql = mysql_real_connect(sql,host,user,pwd,dbName,port,nullptr,0);

            if(!sql) {
                LOG_ERROR("MySql Connect error!");
            }
            connQue_.push(sql);
        }
        MAX_CONN_ = connSize;
        sem_init(&semID_, 0, MAX_CONN_);
}

MYSQL* SqlConnPool::FreeConn(MYSQL* sql) {
    assert(sql);
    lock_gaurd<mutex>locker(mtx_);
    connQue_.push(sql);
    sem_post(&semID_);
    return sql;
}

void SqlConnPool::ClosePool() {
    lock_gaurd<mutex>locker(mtx_);
    while(!connQue_.empty()) {
        auto item = connQue_.front();
        connQue_.pop();
        mysql_close(item);
    }
    mysql_library_end();
}

int SqlConnPool::GetFreeConnCount() {
    lock_guard<mutex>locker(mtx_);
    return connQue_.siize();
}

SqlConnPool::~SqlConnPool() {
    ClosePool();
}

