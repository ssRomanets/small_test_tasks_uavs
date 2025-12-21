#ifndef WIDGET_H
#define WIDGET_H

#include <QPointer>
#include <QWidget>

#include <QFile>
#include <QLabel>
#include <QVBoxLayout>
#include <QPushButton>
#include <QTextEdit>
#include <QTimer>
#include <QTime>

//временной интервал срабатывания таймера в миллисекундах
#define timeInterval 1000
//имя лог-файла
#define logFileName "testLog.txt"

//основной виджет
class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = 0);
    ~Widget();

signals:
    //сигнал передачи информации для записи в лог
    void signalSaveDataToLogFile(const char* logSaveData);

private slots:
    //слот срабатывания таймера
    void slotTimerAlarm();

    //слот запуска таймера
    void startTimer();
    //слот остановки таймера
    void stopTimer();
    //слот очищения информации которая уже загружена в лог по из контрола m_logTextEdit
    void clearOutputInfo();
    //слот записи информации в лог
    void slotSaveDataToLogFile(const char* logSaveData);

private:
    //указатель на таймер
    QPointer<QTimer> m_timer;

    QPointer<QVBoxLayout> m_mainLayout;
    //надпись отображения реального времени по таймеру
    QPointer<QLabel>      m_timeInfoLabel;
    //текстовое поле в которое выодится построчная информация, затем передаваемая в лог
    QPointer<QTextEdit>   m_logTextEdit;

    //кнопка запуска таймера
    QPointer<QPushButton> m_startButton;
    //кнопка остановки таймера
    QPointer<QPushButton> m_stopButton;
    //кнопка очищения всех данных из контрола m_logTextEdit, которые уже переданы в лог
    //обнуления счетчика m_count строк, передаваемых в лог
    QPointer<QPushButton> m_clearOutputInfoButton;

private:
    //счетчик строк, передаваемых в лог
    int m_count{0};
    //строка передаваемая в лог
    QString m_curString;
};

#endif // WIDGET_H







