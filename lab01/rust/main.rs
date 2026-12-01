fn main() {
    let student_name_ru = "Коржов Даниил Кириллович";
    let student_name_en = "Korzhov Daniil Kirillovich";
    let student_number = 10;
    let group_name = "103";
    let language_name = "Rust";

    let student_id = format!("{}/{:02}", group_name, student_number);
    let control_value = 304 * student_number;

    println!("Hello to 304 from {}, number {}, group {}!", student_name_en, student_number, group_name);
    println!("Привет, 304! Это {}, номер {}, группа {}!", student_name_ru, student_number, group_name);
    println!("Student ID: {} | Language: {} | Control: {}", student_id, language_name, control_value);
    println!("Rust student_id: {}", student_id);
}
