#include <stdio.h>
#ifdef _WIN32
#include <windows.h>
#endif

int main(void) {
    const char *student_name_ru = "Коржов Даниил Кириллович";
    const char *student_name_en = "Korzhov Daniil Kirillovich";
    const int student_number = 10;
    const char *group_name = "103";
    const char *language_name = "C";
    char student_id[64];
    const int control_value = 304 * student_number;

#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    snprintf(student_id, sizeof student_id, "%s/%02d", group_name, student_number);
    printf("Hello to 304 from %s, number %d, group %s!\n",
           student_name_en, student_number, group_name);
    printf("Привет, 304! Это %s, номер %d, группа %s!\n",
           student_name_ru, student_number, group_name);
    printf("Student ID: %s | Language: %s | Control: %d\n",
           student_id, language_name, control_value);
    return 0;
}
