#ifndef TRANSFORMATIONS_H
#define TRANSFORMATIONS_H

#include <vector>
#include <iostream>
#include <unordered_set>

//максимальный размер входных данных
#define maxStringLength 40000

//функция определения самого результата maxLength
void defResultTask(const std::string& workString, int& maxLength)
{
    //фиксируем результат на определенном этапе
    maxLength = workString.length() > maxLength ? workString.length() : maxLength;
}

//функция получения длины максимальной подстроки в искомой строке
inline int lengthOfLongestSubstring(const std::string& stringData)
{
    //переменная искомого результата
    int maxLength = 0;

    //вспомогательная строка
    std::string workString;
    workString.clear();

    //счетчик по символам искомой строки stringData
    int count = 0;
    do
    {
        //когда рабочая строка workString не пустая то ее нужно проанализировать
        if (workString.size()>0)
        {
            //проверяем существует ли повторяющийся символ stringData.at(count) в рабочей строке workString
            auto stringIter = std::find(workString.begin(), workString.end(), stringData.at(count));
            if (stringIter != workString.end())
            {
                //определяем длину вспомогательной строки workString, это на данном этапе считаем возможным результатом решаемой задачи
                defResultTask(workString, maxLength);

                //это действие делается для того, чтобы учесть случаи тагого типа
                //при введенной строке stringData "abcabcbb" ответы по строкам  "abc", "bca" и "cab" являются равноправными между собой.
                //укорачиваем строку workString до места нахождения повторяемого элемента включительно
                workString.erase(0, std::distance(workString.begin(), stringIter)+1);
            }
        }
        //продолжаем расширять вспомогательную строку workString
        workString.push_back(stringData.at(count));
        //увеличиваем посимвольный счетчик символов строки workString на единицу
        count++;

        //это говорит о том что весь исходные текст в виде строки перебран
        //и в последний раз вызываем функцию определения результата defResultTask
        if (count == stringData.size())
        {
            defResultTask(workString, maxLength);
            workString.clear();
        }
    }
    while (count <= stringData.size()-1);
    //результат maxLength получен и отправляется для отсчета
    return maxLength;
}

#endif // TRANSFORMATIONS_H

