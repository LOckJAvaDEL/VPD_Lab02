package main

import "fmt"

func main() {
    const student_name_ru = "Коржов Даниил Кириллович"
    const student_name_en = "Korzhov Daniil Kirillovich"
    const student_number = 10
    const group_name = "103"
    const language_name = "Go"

    studentID := fmt.Sprintf("%s/%02d", group_name, student_number)
    control_value := 304 * student_number

    fmt.Printf("Hello to 304 from %s, number %d, group %s!\n", student_name_en, student_number, group_name)
    fmt.Printf("Привет, 304! Это %s, номер %d, группа %s!\n", student_name_ru, student_number, group_name)
    fmt.Printf("Student ID: %s | Language: %s | Control: %d\n", studentID, language_name, control_value)
}
