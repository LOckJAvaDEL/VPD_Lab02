#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#ifdef _WIN32
#include <windows.h>
#endif

int main() {
    const std::string student_name_ru = "Коржов Даниил Кириллович";
    const std::string student_name_en = "Korzhov Daniil Kirillovich";
    const int student_number = 10;
    const std::string group_name = "103";
    const std::string language_name = "C++";
    const int control_value = 304 * student_number;

#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    std::ostringstream id_stream;
    id_stream << group_name << '/' << std::setfill('0') << std::setw(2) << student_number;
    const std::string student_id = id_stream.str();
    std::cout << "Hello to 304 from " << student_name_en << ", number "
              << student_number << ", group " << group_name << "!\n";
    std::cout << "Привет, 304! Это " << student_name_ru << ", номер "
              << student_number << ", группа " << group_name << "!\n";
    std::cout << "Student ID: " << student_id << " | Language: " << language_name
              << " | Control: " << control_value << '\n';
    return 0;
}
