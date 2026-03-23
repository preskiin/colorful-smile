#include <string>
using namespace std;
// Класс преобразования значения температуры в процент нагретости, где ниже порога - 0%, выше порога - 100%
class PercentConverter
{
private:
    double _low, _high;
public:
    //конструктор по умолчанию
    PercentConverter()
    {
        _low = 1;
        _high = 100;
    }
    //конструктор с параметрами
    PercentConverter(double lower, double upper)
    {
        _low = lower;
        _high = upper;
    }
    // функция получения процента
    int GetPercent(double value)
    {
        if (value < _low)
            return 0;
        else if (value > _high)
            return 100;
        else
        {
            int tmp = (int)((value - _low) / (_high - _low) * 100) % 101;
            return tmp;
        }
    }
};
//Класс получения значения RGB из значения процента нагретости
class ColorGetter
{
private:
    unsigned char _arr[3];
public:
    // констурктор по умолчанию
    ColorGetter()
    {
        _arr[0] = 0;
        _arr[1] = 0;
        _arr[2] = 0;
    }
    /// <summary>
    /// Функция получению rgb-значения
    /// </summary>
    /// <param name="value">Значение процента активности</param>
    /// <returns>RGB-градиент значение от синего к красному</returns>
    void GetColorFromPercent(int percent)
    {
        _arr[0] = _arr[1] = _arr[2] = 0;
        int centerPercentValue = 50; //центральный процент по всему диапазону. Его подбираем самостоятельно, выбирая, в каком проценте диапазона находится "центр"
        if (percent <= centerPercentValue)
        {
            _arr[0] = 255 - GetColorLevelAccordingToCenter(percent, centerPercentValue);
            _arr[1] = GetColorLevelAccordingToCenter(percent, centerPercentValue);
        }
        else if (percent > centerPercentValue)
        {
            _arr[1] = 255 - GetColorLevelAccordingToCenter(percent, centerPercentValue);
            _arr[2] = GetColorLevelAccordingToCenter(percent, centerPercentValue);
        }
    }
    // вспомогательна функция для "центрирования" цвета
private: int GetColorLevelAccordingToCenter(int percent, int centralPercent)
{
    double colorStep = 0.0;
    if (percent <= centralPercent)
    {
        colorStep = 255.0 / (double)centralPercent;
        return (int)(percent * colorStep);
    }
    else
    {
        colorStep = 255.0 / (100.0 - (double)centralPercent);
        return (int)((percent - centralPercent) * colorStep);
    }
}
       // функции получения значения конкретного байта цвета
public: unsigned char GetR()
{
    return _arr[2];
}
public: unsigned char GetG()
{
    return _arr[1];
}
public: unsigned char GetB()
{
    return _arr[0];
}
      /// <summary>
      /// Функция преобразования в текстовую строку значений класса ColorGetter
      /// </summary>
public: string ToText()
{
    return to_string(_arr[2]) + ", " + to_string(_arr[1]) + ", " + to_string(_arr[0]);
}
      /// <summary>
      /// Функция вывод примера цвета в консоль
      /// </summary>
public: void ShowColorSample()
{
    // Устанавливаем цвет фона в заданный RGB
    std::cout << "\033[48;2;" << (int)_arr[2] << ";" << (int)_arr[1] << ";" << (int)_arr[0] << "m";
    // Печатаем несколько пробелов, чтобы получился прямоугольник
    std::cout << "   "; // три пробела
    // Сбрасываем настройки, чтобы дальше печатать обычным цветом
    std::cout << "\033[0m\n";
}
};
//Класс для рисования в консоли. в реальности вряд ли пригодится
class DrawField
{
private:
    int _height;
    int _width;
    bool *_field;
    void SetDote(int x, int y)
    {
        if (x!=-842150451 && y!=-842150451)
            _field[x + _width * (y - 1)] = true;

    }
public :
    DrawField()
    {
        _height = 0;
        _width = 0;
        _field = new bool[0];
    }
    DrawField(int height, int width)
    {
        _height = height;
        _width = width;
        _field = new bool[_height * _width];
        for (int i = 0; i < _height*_width; i++)
        {
            _field[i] = false;
        }
    }
    void ClearField()
    {
        for (int i = 0; i < _height * _width; i++)
            _field[i] = false;
    }

    void SetAllDotes(int* allPairs, int size)
    {
        for (int i = 0; i < size / 2; i++)
        {
            SetDote(allPairs[i * 2], allPairs[i * 2 + 1]);
        }
    }
    void ShowField(unsigned char arr[3])
    {
        for (int y0 = _height; y0 >0 ; y0--)
        {
            for (int x0 = 1; x0 <= _width; x0++)
            {
                if (_field[x0 + _width * (y0 - 1) - 1])
                    cout << "\033[48;2;" << (int)arr[0] << ";" << (int)arr[1] << ";" << (int)arr[2] << "m" << " " << "\033[0m";
                else
                    cout << " ";
                if ((x0 + _width * (y0 - 1)) % _width == 0)
                    cout << endl;
            }
        }
    }
    ~DrawField()
    {
        delete[] _field;
    }
};

class FunctionValue 
{
private:
    /*int* _x;
    int* _y;*/
    double _k;
public :
    FunctionValue()
    {
        _k = -1;
        /*_x = new int(0);
        _y = new int(0);*/
    }
    FunctionValue(int percentValue)
    {
        _k = -1.0 + 2.0 / 50.0 * abs((double)percentValue - 50);
    }
    // Улыбка масштабируема... Но стоит задумываться о толщине пера... В рамках поля 2х2 получится так себе смайлик, а в рамках поля 1000х1000 глаза или улыбка не будут заметны 
    // Первое число - количество точек расчетов => чем больше число, тем больше расчетов => потенциальные "разрывы" улыбки исчезают
    // Второе число - размер поля (длина или ширина), считается, что поле квадратное
    int* Calculate(int arraySize, int fieldSize)
    {
        int* allPairs = new int[arraySize]; 
        double cosDistortion = fieldSize * 0.25; // fieldSize * 0.25  - множитель искажения cos (влияет на величину изгиба cos + корректировку смещений графика при изменении коэф-та k)
        double offsetX = (double)fieldSize / 2.0; // fieldSize / 2.0  - смещение вправо по оси X (сдвигаем середину улыбки на это количество пикселей)
        double offsetY = fieldSize * 0.35; // fieldSize * 0.35  - смещение вверх по оси Y (сдвигаем середину улыбки на это количество пикселей)
        double step = (fieldSize / 2.0) / ((arraySize - 4) / 2.0 - 1);
        for (int i = 0; i <= ((arraySize - 4)/2-1)/2; i++)
        {
            allPairs[i * 2] = (int)round(cosDistortion + step*i);
            allPairs[i * 2 + 1] = (int)round(cosDistortion * _k * cos(((cosDistortion + step * i) - offsetX) / cosDistortion) - cosDistortion * _k + offsetY);
            allPairs[arraySize - 4 - (i * 2 + 1)] = allPairs[i * 2 + 1];
            allPairs[arraySize - 4 - (i * 2 + 1 + 1)] = fieldSize - allPairs[i * 2];
        }

        /*int* allPairs = new int[26];
        for (int x = 5; x <= 15; x++)
        {
            allPairs[(x - 5) * 2] = x;
            allPairs[(x - 5) * 2 + 1] = (int)round(5 * _k * cos((x - 10) / 5) - 5 * _k + 7);
        }*/

        allPairs[arraySize - 4] = (int)(fieldSize / 2 * 0.6);
        allPairs[arraySize - 3] = (int)(fieldSize * 0.75);
        allPairs[arraySize - 2] = (int)(fieldSize / 2 * 1.4);
        allPairs[arraySize - 1] = (int)(fieldSize * 0.75);
        return allPairs;
        //y=5k*cos((x-10)/5)+7-5k
    }
    
};
