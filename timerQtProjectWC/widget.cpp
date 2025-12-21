#include "widget.h"
#include "logThread.h"
#include "windows.h"

Widget::Widget(QWidget *parent)  : QWidget(parent)
{
    m_logThread = new logThread();

    m_timeInfoLabel = new QLabel("");
    QFont font("Times", 18, QFont::Bold);
    m_timeInfoLabel->setFont(font);
    m_timeInfoLabel->setText("Текущее время " + QTime::currentTime().toString("hh:mm:ss"));

    m_logTextEdit   = new QTextEdit(this);

    m_startButton            = new QPushButton(tr("start"), this);
    m_stopButton             = new QPushButton(tr("stop"),  this);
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

    //запускаем поток записи логов m_logThread
    m_logThread->start();
}

Widget::~Widget()
{
    //нужно поток записи логов остановить и завершить по нормальному
    if (m_logThread->isRunning())
    {
        m_logThread->terminate();
        m_logThread->wait();
        m_logThread->exit();
    }
}

//таймер срабатывает
void Widget::slotTimerAlarm()
{
    //фиксируем изменяемое текущее время по таймеру
    m_timeInfoLabel->setText("Текущее время " + QTime::currentTime().toString("hh:mm:ss"));

    //формируем новую строку данных по счетчику m_count
    m_curString = QString::fromStdString("Tick %1").arg(m_count);

    //выводим данные, передаваемые в лог-файл на многострочное текстовое окно m_logTextEdit
    m_logTextEdit->append(m_curString);

    //этим явление необходимо для того, чтобы разбудить поток m_logThread и в нем записать строку (m_curString+"\n").toStdString() в лог
    m_logThread->m_logDataQueue.push((m_curString+"\n").toStdString());

    //пробуждаем поток m_logThread
    m_logThread->wakeOne();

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
    m_logTextEdit->clear();
    m_count = 0;
}
