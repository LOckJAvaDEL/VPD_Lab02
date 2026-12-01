:- encoding(utf8).

student('Коржов Даниил Кириллович', 'Korzhov Daniil Kirillovich', 10, '103', 'Prolog').

control_value(Control) :-
    student(_, _, Number, _, _),
    Control is 304 * Number.

main :-
    % Windows Unicode console streams have a fixed wchar_t encoding.
    % Files and pipes use UTF-8; the console keeps its native encoding.
    (   stream_property(user_output, encoding(wchar_t))
    ->  true
    ;   set_stream(user_output, encoding(utf8))
    ),
    student(NameRu, NameEn, Number, Group, Language),
    control_value(Control),
    format(atom(StudentID), '~w/~|~`0t~d~2+', [Group, Number]),
    format('Hello to 304 from ~w, number ~d, group ~w!~n', [NameEn, Number, Group]),
    format('Привет, 304! Это ~w, номер ~d, группа ~w!~n', [NameRu, Number, Group]),
    format('Student ID: ~w | Language: ~w | Control: ~d~n', [StudentID, Language, Control]).
