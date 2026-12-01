using System;
using System.Text;

string student_name_ru = "Коржов Даниил Кириллович";
string student_name_en = "Korzhov Daniil Kirillovich";
int student_number = 10;
string group_name = "103";
string language_name = "C#";

Console.OutputEncoding = new UTF8Encoding(false);
string student_id = $"{group_name}/{student_number:D2}";
int control_value = 304 * student_number;

Console.WriteLine($"Hello to 304 from {student_name_en}, number {student_number}, group {group_name}!");
Console.WriteLine($"Привет, 304! Это {student_name_ru}, номер {student_number}, группа {group_name}!");
Console.WriteLine($"Student ID: {student_id} | Language: {language_name} | Control: {control_value}");
