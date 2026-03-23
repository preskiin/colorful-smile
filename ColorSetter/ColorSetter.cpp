#include <iostream>
#include "Header.h"
using namespace std;

int main()
{
    // Инициализация рабочих объектов
    PercentConverter percentConverter = PercentConverter(10, 35); // инициализация объекта-конвертера в проценты. 
    //В параметры передать сначала нижнюю потом верхнюю границы значений (синюю, потом красную границы значений)
    ColorGetter* colorGetter = new ColorGetter(); //инициализация объекта для преобразования процента в цвет rgb 
    int value = 0; // поле значение пользователя
    int percent = 0; // поле процента для преобразования
    int size = 20;
    DrawField* field = new DrawField(size, size); // размер поля длина*ширина
    FunctionValue* calculator ;
    string str = "";
    for (int i = 0; i < size; i++)
        str += "=";

    for (int i = 10; i <= 44; i++)
    {
        percent = percentConverter.GetPercent(i);
        colorGetter->GetColorFromPercent(percent);
        cout << "Temperature=" << i << "C" << endl;
        colorGetter->ShowColorSample();
        cout << "RED=" << (int)colorGetter->GetR() << endl;
        cout << "GREEN=" << (int)colorGetter->GetG() << endl;
        cout << "BLUE=" << (int)colorGetter->GetB() << endl;
        cout << "------" << endl;

        calculator = new FunctionValue(percent);
        unsigned char tmpArr[3] = { colorGetter->GetR(), colorGetter->GetG(), colorGetter->GetB() };
        int* calculatedPairs = calculator->Calculate(54, size);
        field->SetAllDotes(calculatedPairs, 54);
        cout << str << endl;
        field->ShowField(tmpArr);
        cout << str << endl;
        field->ClearField();
    }
    delete colorGetter;
    delete field;
    delete calculator;
}
