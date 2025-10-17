#define cimg_use_jpeg
#define cimg_OS 1

#include <iostream> 
#include <cmath>
#include "cimg/CImg.h"

using namespace std;
using namespace cimg_library;

int main() {

    CImg<unsigned char> image1;
    image1.load("../test_images/3.jpg");

    CImg<unsigned char> image2(image1.width() * 2, image1.height() * 2, 1, 3);
    CImg<unsigned char> image3(image1.width(), image1.height(), 1, 3);
    CImg<unsigned char> image4(image1.width(), image1.height(), 1, 3);

    int c = 0;
    int f = 0;

    double a = 1;
    double e = 1;
    cout << "Холст для преобразованного изображения увеличен в два раза, чтобы можно было увеличивать масштаб изображения\n";
    cout << "Введите длину переноса по оси Х: ";
    cin >> c;
    cout << "Введите длину переноса по оси Y: ";
    cin >> f;
    cout << "Введите новый масштаб по оси Х (от 0 до 2, иначе изображение будет обрезано): ";
    cin >> a;
    cout << "Введите новый масштаб по оси Y (от 0 до 2, иначе изображение будет обрезано): ";
    cin >> e;

    
    for (size_t y = 0; y < image1.height(); y++)
    {
        for (size_t x = 0; x < image1.width(); x++)
        {
            unsigned char color[] = { 
                image1(x, y, 0, 0),
                image1(x, y, 0, 1),
                image1(x, y, 0, 2)
            };

            int i = static_cast<int>(static_cast<double>(x + c) * a) ; 
            int j = static_cast<int>(static_cast<double>(y + f) * e) ; 
            
            if(i >= 0 && i < image2.width() && j >= 0 && j < image2.height())
                image2.draw_point(i, j, color);
        }
    }
    // использую обратные функции для удаления пробелов при положительном мастабировании
    for (size_t j = 0; j < image2.height(); j++)
    {
        for (size_t i = 0; i < image2.width(); i++)
        {
            int x = static_cast<int>(static_cast<double>(i) / a) - c; 
            int y = static_cast<int>(static_cast<double>(j) / e) - f; 
            
            if(x >= 0 && x < image1.width() && y >= 0 && y < image1.height()){
                unsigned char color[] = { 
                    image1(x, y, 0, 0),
                    image1(x, y, 0, 1),
                    image1(x, y, 0, 2)
                };

                if(i >= 0 && i < image2.width() && j >= 0 && j < image2.height())
                    image2.draw_point(i, j, color);
            }
        }
    }
    
    image2.save_pnm_p3("output_modified.ppm");
    image2.display("Modified");

    for (size_t j = 0; j < image2.height(); j++)
    {
        for (size_t i = 0; i < image2.width(); i++)
        {
            unsigned char color[] = { 
                image2(i, j, 0, 0),
                image2(i, j, 0, 1),
                image2(i, j, 0, 2)
            };

            int x = static_cast<int>(static_cast<double>(i) / a)  - c; 
            int y = static_cast<int>(static_cast<double>(j)/ e) - f;

            if(x >= 0 && x < image3.width() && y >= 0 && y < image3.height())
                image3.draw_point(x, y, color);
        }
    }
    //использую обратные функции для удаления пробелов при возвращении из меньшего мастаба
    for (size_t y = 0; y < image3.height(); y++)
    {
        for (size_t x = 0; x < image3.width(); x++)
        {
            int i = static_cast<int>(static_cast<double>(x + c) * a); 
            int j = static_cast<int>(static_cast<double>(y + f) * e);
            
            if(i >= 0 && i < image2.width() && j >= 0 && j < image2.height()){
                unsigned char color[] = { 
                    image2(i, j, 0, 0),
                    image2(i, j, 0, 1),
                    image2(i, j, 0, 2)
                };

                if(x >= 0 && x < image3.width() && y >= 0 && y < image3.height())
                    image3.draw_point(x, y, color);
            }
        }
    }
    
    image3.save_pnm_p3("output_restored.ppm");
    image3.display("Restored");
    
    // i = 1 / e^-x' -> x' = -ln(1/i)
    for (size_t j = 0; j < image4.height(); j++)
    {
        for (size_t i = 0; i < image4.width(); i++)
        {
            int x = static_cast<int>(-1.0 * log(1.0 / static_cast<double>(i))); 
            int y = j;
            
            if(x >= 0 && x < image1.width() && y >= 0 && y < image1.height()){
                unsigned char color[] = { 
                    image1(x, y, 0, 0),
                    image1(x, y, 0, 1),
                    image1(x, y, 0, 2)
                };

                if(i >= 0 && i < image4.width() && j >= 0 && j < image4.height())
                    image4.draw_point(i, j, color);
            }
        }
    }

    image4.save_pnm_p3("output_func.ppm");
    image4.display("Func");

    return 0;    
}