#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>

#define RD "D:/zv.ppm"
#define WD "D:/new_image.ppm"
using namespace std;

struct RGB {
    unsigned char r, g, b;
};

class Image1
{
public:
    int width, height;
    std::vector<RGB> pixels;

    Image1(const string& filepath)
    {
        ifstream stream(filepath, ios::binary);
        if (!stream) {
            cout << "невозможно открыть файл" << endl;
            return;
        }
        stream.ignore(100, '\n');
        stream >> width >> height;
        stream.ignore(100, '\n');
        stream.ignore(100, '\n');

        pixels.resize(width * height);
        stream.read(reinterpret_cast<char*>(pixels.data()), pixels.size() * sizeof(RGB));
    }

    void Replace_Pixel(int x, int y, unsigned char r, unsigned char g, unsigned char b)
    {
        if (x >= 0 && x < width && y >= 0 && y < height) {
            pixels[y * width + x] = { r, g, b };
        }
    }

    bool Save_image(const string& filepath)
    {
        ofstream stream(filepath, ios::binary);
        if (!stream) {
            cout << "не удалось создать файл" << endl;
            return false;
        }
        stream << "P6\n" << width << " " << height << "\n255\n";
        stream.write(reinterpret_cast<const char*>(pixels.data()), pixels.size() * sizeof(RGB));
        return true;
    }
};

int main()
{
    Image1 image(RD);

    // Разместить точку цвета (0,127,127) в верхний левый угол
    image.Replace_Pixel(0, 0, 0, 127, 127);

    // Разместить точку цвета (127,0,127) в правый верхний угол
    image.Replace_Pixel(image.width - 1, 0, 127, 0, 127);

    // Разместить точку цвета (127,127,0) в центр левого столбца
    int center_y = image.height / 2;
    image.Replace_Pixel(0, center_y, 127, 127, 0);

    image.Save_image(WD);

    cout << "Изображение успешно обработано!" << endl;
    cout << "Размер изображения: " << image.width << "x" << image.height << endl;
    cout << "Точки размещены:" << endl;
    cout << "- Верхний левый угол (0,0): (0,127,127)" << endl;
    cout << "- Верхний правый угол (" << image.width - 1 << ",0): (127,0,127)" << endl;
    cout << "- Центр левого столбца (0," << center_y << "): (127,127,0)" << endl;

    return 0;
}