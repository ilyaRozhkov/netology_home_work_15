#include <iostream>
#include <windows.h>
#include <string>
#include <fstream>
#include <cstdlib> 

class Address {
private:
    std::string city;
    std::string street;
    int house;
    int apartment;

public:
    Address(const std::string& c, const std::string& s, int h, int a)
        : city(c), street(s), house(h), apartment(a) {
    }

    std::string get_output_address() const {
        return city + ", " + street + ", " + std::to_string(house) + ", " + std::to_string(apartment);
    }

    std::string get_city() const {
        return city;
    }
};

void sort(Address** addresses, int size) {
    for (int i = 0; i < size - 1; ++i) {
        for (int j = 0; j < size - i - 1; ++j) {
            if (addresses[j]->get_city() > addresses[j + 1]->get_city()) {
                Address* temp = addresses[j];
                addresses[j] = addresses[j + 1];
                addresses[j + 1] = temp;
            }
        }
    }
}

int main()
{
    setlocale(LC_ALL, "Russian");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
 
    std::ifstream in("in.txt");
    if (!in.is_open()) {
        std::cerr << "Ошибка открытия файла in.txt" << std::endl;
        return 1;
    }

    std::string n_str;
    std::getline(in, n_str);
    int N = std::atoi(n_str.c_str());

    Address** addresses = new Address * [N];

    for (int i = 0; i < N; ++i) {
        std::string city, street, house_str, apartment_str;

        std::getline(in, city);
        std::getline(in, street);
        std::getline(in, house_str);
        std::getline(in, apartment_str);

        int house = std::atoi(house_str.c_str());
        int apartment = std::atoi(apartment_str.c_str());

        addresses[i] = new Address(city, street, house, apartment);
    }
    in.close();

    sort(addresses, N);

    std::ofstream out("out.txt");
    if (!out.is_open()) {
        std::cerr << "Ошибка открытия файла out.txt" << std::endl;
        for (int i = 0; i < N; ++i) delete addresses[i];
        delete[] addresses;
        return 1;
    }

    out << N << std::endl;
    for (int i = 0; i < N; ++i) {
        out << addresses[i]->get_output_address() << std::endl;
    }
    out.close();

    for (int i = 0; i < N; ++i) delete addresses[i];
    delete[] addresses;

    return 0;

}
