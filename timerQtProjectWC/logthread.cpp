#include "logThread.h"
#include <fstream>

logThread::logThread(QObject* parent){}

logThread::~logThread(){}

//запускаем сам процесс передачи данных в лог
void logThread::run()
{
    m_mutex.lock();    

    //этот поток на данный момент засыпает, а проснется когда условие (m_logDataQueue.empty()) нарушится.

    //фундаментальный принцип
    //когда условие не выполняется, поток, ожидающий его, переходит в состояние ожидания,
    //освобождая процессорное время. Другой поток, который изменяет состояние,
    //может «разбудить» ожидающий поток, когда условие станет истинным.
    while (m_logDataQueue.empty())
    {
        m_logDataQueueNotEmpty.wait(&m_mutex);

        //осуществляем запись в лог всех элементов очереди при нарушении условия (m_logDataQueue.empty())
        std::ofstream fileTestLog;
        // окрываем лог файл для дозаписи
        fileTestLog.open(logFileName, std::ios::app);
        if (fileTestLog.is_open())
        {
            //осуществдяем построчно из очереди запись каждой новой строки в лог
            while (!m_logDataQueue.empty())
            {
                fileTestLog<<m_logDataQueue.front().c_str();
                //из очереди m_logDataQueue удаляем первый элемент m_logDataQueue.front()
                m_logDataQueue.pop();
            }
            // закрываем лог файл для дозаписи
            fileTestLog.close();
        }
    }
    m_mutex.unlock();
}

//пробуждаем поток
void logThread::wakeOne()
{
    //активируем условную переменную m_logDataQueueNotEmpty на проверку условия m_logDataQueue.empty()
    m_logDataQueueNotEmpty.wakeOne();
}
