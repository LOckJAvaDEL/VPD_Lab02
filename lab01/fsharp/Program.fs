open System
open System.Text

let student_name_ru: string = "Коржов Даниил Кириллович"
let student_name_en: string = "Korzhov Daniil Kirillovich"
let student_number: int = 10
let group_name: string = "103"
let language_name: string = "F#"

Console.OutputEncoding <- UTF8Encoding(false)
let student_id = sprintf "%s/%02d" group_name student_number
let control_value = 304 * student_number

printfn "Hello to 304 from %s, number %d, group %s!" student_name_en student_number group_name
printfn "Привет, 304! Это %s, номер %d, группа %s!" student_name_ru student_number group_name
printfn "Student ID: %s | Language: %s | Control: %d" student_id language_name control_value

// Конвейер: слова -> длины слов -> сумма длин.
let letters =
    student_name_en.Split(' ', StringSplitOptions.RemoveEmptyEntries)
    |> Array.map String.length
    |> Array.sum
printfn "Name letters without spaces: %d" letters
