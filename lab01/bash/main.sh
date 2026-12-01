#!/usr/bin/env bash
set -euo pipefail

student_name_ru='Коржов Даниил Кириллович'
student_name_en='Korzhov Daniil Kirillovich'
student_number=10
group_name='103'
language_name='Bash'

printf -v student_id '%s/%02d' "$group_name" "$student_number"
control_value=$((304 * student_number))

printf 'Hello to 304 from %s, number %d, group %s!\n' "$student_name_en" "$student_number" "$group_name"
printf 'Привет, 304! Это %s, номер %d, группа %s!\n' "$student_name_ru" "$student_number" "$group_name"
printf 'Student ID: %s | Language: %s | Control: %d\n' "$student_id" "$language_name" "$control_value"

# Настоящий pipe передает строку из printf программе wc.
word_count=$(printf '%s\n' "$student_name_en" | wc -w)
printf 'Name word count: %d\n' "$word_count"
