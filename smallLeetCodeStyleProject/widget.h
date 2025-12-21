#ifndef WIDGET_H
#define WIDGET_H

#include <QPointer>
#include <QWidget>
#include <QLabel>
#include <QTextEdit>
#include <QPushButton>
#include <QVBoxLayout>

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = 0);
    ~Widget();

private:
    QPointer<QVBoxLayout> m_mainLayout;
    //надпись заголовка
    QPointer<QLabel>      m_captionLabel;
    //многострочное поле ввода искомого текста
    QPointer<QTextEdit>   m_inputDataTextEdit;
    //надпись вывода результата
    QPointer<QLabel>      m_resultInfoLabel;

    //кнопка получения результата
    QPointer<QPushButton> m_outputResultButton;
    //кнопка очищения входных данных и результата если он есть
    QPointer<QPushButton> m_clearInfoButton;

private slots:
    //слот получения искомого результата
    void slotOutputResult();
    //слот очищения введенного текста в контроле m_inputDataTextEdit
    //и полученого результата в надписи m_resultInfoLabel, если он представлен
    void slotClearInfo();
};

#endif // WIDGET_H
