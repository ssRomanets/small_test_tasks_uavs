#ifndef LOGTHREAD_H
#define LOGTHREAD_H

#include <QSharedPointer>
#include <QThread>
#include <QWaitCondition>
#include <QMutex>
#include <queue>

//имя лог-файла
#define logFileName "testLog.txt"

//поток записи трок в лог
class logThread: public QThread
{
    Q_OBJECT

public:
    logThread(QObject* parent = nullptr);
    ~logThread();

    //основная функция потока
    void run();

    //функция пробуждения потока
    void wakeOne();

public:
    //очередь сообщений для записи в лог
    std::queue<std::string> m_logDataQueue;

    //условная переменная активируется когда очередь m_logDataQueue пустая
    QWaitCondition m_logDataQueueNotEmpty;
    //мьютекс, который "привязывается" к условной переменной m_logDataQueueNotEmpty
    QMutex         m_mutex;
};
#endif // LOGTHREAD_H
