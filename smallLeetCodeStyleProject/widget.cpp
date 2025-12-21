#include "widget.h"
#include "transformations.h"

#include <iostream>
#include <windows.h>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
{
    m_captionLabel = new QLabel("input Text");
    m_inputDataTextEdit  = new QTextEdit(this);
    m_resultInfoLabel = new QLabel("Result info:");

    m_outputResultButton  = new QPushButton(tr("output result"), this);
    m_clearInfoButton = new QPushButton(tr("clear info"), this);

    m_mainLayout = new QVBoxLayout(this);
    m_mainLayout->addWidget(m_captionLabel);
    m_mainLayout->addWidget(m_inputDataTextEdit);
    m_mainLayout->addWidget(m_resultInfoLabel);
    m_mainLayout->addWidget(m_outputResultButton);
    m_mainLayout->addWidget(m_clearInfoButton);
    setLayout(m_mainLayout);

    connect(m_outputResultButton,   &QPushButton::clicked, this, &Widget::slotOutputResult);
    connect(m_clearInfoButton, &QPushButton::clicked, this, &Widget::slotClearInfo);
}

Widget::~Widget(){}

//получаем искомый результат
void Widget::slotOutputResult()
{
    //определяем длину введенного текста в контрол m_inputDataTextEdit
    int inputTextLength = m_inputDataTextEdit.data()->toPlainText().size();

    //если длина введенного текста не превышает установленный размер то осуществляем решение поставленной задачи
    if ((inputTextLength > 0) &&   (inputTextLength <= maxStringLength))
    {
        //фиксируем время в миллисекундах в начале выполнения поставленной задачи
        int timeIn = GetTickCount();
        //решаем поставленную задачу
        int resultLength = lengthOfLongestSubstring(m_inputDataTextEdit.data()->toPlainText().toStdString());
        //фиксируем время в миллисекундах при получении результата
        int timeFn = GetTickCount();

        //выводим размер максимальной подстроки введенного текста в символах и время за которое этот результат был получен
        QString resultInfoString = QString::fromStdString("Result info: max string length %1 is defined at time %2 ms.").arg(resultLength).arg(timeFn - timeIn);
        m_resultInfoLabel->setText(resultInfoString);

    }
}

//очищаем введенный текст в контроле m_inputDataTextEdit и полученый результата в надписи m_resultInfoLabel, если он представлен
void Widget::slotClearInfo()
{
    //введенный текст очищается в контроле m_inputDataTextEdit, если он есть
    m_inputDataTextEdit->clear();
    //полуенный результат из контрола устраняется, если он в нем уже имеется
    m_resultInfoLabel->setText("Result info:");
}
