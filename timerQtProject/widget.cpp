#include "widget.h"
#include <iostream>
#include <windows.h>
#include <fstream>

Widget::Widget(QWidget *parent) : QWidget(parent)
{
    m_timeInfoLabel = new QLabel("");
    QFont font("Times", 18, QFont::Bold);
    m_timeInfoLabel->setFont(font);
    m_timeInfoLabel->setText("Текущее время " + QTime::currentTime().toString("hh:mm:ss"));

    m_logTextEdit   = new QTextEdit(this);

    m_startButton            = new QPushButton(tr("start"), this);
    m_stopButton             = new QPushButton(tr("stop"), this);
    m_clearOutputInfoButton  = new QPushButton(tr("clear output info"), this);

    m_mainLayout = new QVBoxLayout(this);
    m_mainLayout->addWidget(m_timeInfoLabel        );
    m_mainLayout->addWidget(m_logTextEdit          );
    m_mainLayout->addWidget(m_startButton          );
    m_mainLayout->addWidget(m_stopButton           );
    m_mainLayout->addWidget(m_clearOutputInfoButton);
    setLayout(m_mainLayout);

    m_timer = new QTimer;
    connect(m_timer, &QTimer::timeout, this, &Widget::slotTimerAlarm);
    connect(m_startButton, &QPushButton::clicked, this, &Widget::startTimer);
    connect(m_stopButton, &QPushButton::clicked, this, &Widget::stopTimer);
    connect(m_clearOutputInfoButton, &QPushButton::clicked, this, &Widget::clearOutputInfo);

    connect(this, &Widget::signalSaveDataToLogFile, this, &Widget::slotSaveDataToLogFile);
}

Widget::~Widget(){}

//таймер срабатывает
void Widget::slotTimerAlarm()
{
    //фиксируем изменяемое текущее время по таймеру
    m_timeInfoLabel->setText("Текущее время " + QTime::currentTime().toString("hh:mm:ss"));

    //формируем новую строку данных по счетчику m_count
    m_curString = QString::fromStdString("Tick %1").arg(m_count);

    //выводим данные, передаваемые в лог-файл на многострочное текстовое окно m_logTextEdit
    m_logTextEdit->append(m_curString);

    //активиуем сигнал записи новой строки m_curString в лог-файл
    emit signalSaveDataToLogFile((m_curString+"\n").toStdString().c_str());
    //счетчик информативных строк в лог увеличиваем
    m_count++;
}

//запускаем таймер
void Widget::startTimer()
{
    if (!m_timer->isActive()) m_timer->start(timeInterval);
}

//останавливаем таймер
void Widget::stopTimer()
{
    if (m_timer->isActive()) m_timer->stop();
}

//очищаем информацию которая уже загружена в лог из контрола m_logTextEdit
//счетчик строк, которые записываются в лог обнуляем
void Widget::clearOutputInfo()
{
    m_count = 0;
    m_logTextEdit->clear();
}

//записываем построчную информацию logSaveData в лог
void Widget::slotSaveDataToLogFile(const char* logSaveData)
{    
    std::ofstream fileTestLog;
    // окрываем лог файл для записи в конец
    fileTestLog.open(logFileName, std::ios::app);
    if (fileTestLog.is_open())
    {
        //проводим запись
        fileTestLog<<logSaveData;
        //закрываем лог
        fileTestLog.close();
    }
}
