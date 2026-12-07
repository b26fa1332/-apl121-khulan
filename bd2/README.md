GPA Student Management System

1. Төслийн тухай

Энэхүү төсөл нь C хэл дээр бичигдсэн оюутны мэдээлэл удирдах систем юм. Оюутны ID, нэр, GPA мэдээллийг бүртгэх, харах, хайх, GPA-аар эрэмбэлэх болон дундаж GPA тооцоолох боломжтой.

2. Ашигласан технологи

* Programming Language: C
* Compiler: GCC
* Flowchart: Flowgorithm

3. Програмын боломжууд

1. Оюутан нэмэх
2. Оюутнуудын мэдээлэл харах
3. ID-аар хайх
4. Нэрээр хайх
5. GPA-аар эрэмбэлэх
6. Дундаж GPA тооцоолох
7. Мэдээллийг файлд хадгалах, дахин ачаалах

4. Ажиллуулах заавар

1. main.c файлыг GCC compiler дээр нээнэ.
2. Програмыг compile хийнэ.
3. Үүссэн програмыг ажиллуулна.

Compile command:

gcc main.c -o gpa
./gpa

5. Файлын бүтэц

* main.c – Үндсэн C програм
* design.fprg – Flowgorithm файл
* design.png – Flowchart зураг
* tests.md – Туршилтын тохиолдлууд
* data/students.txt – Оюутны мэдээллийн файл
* AI_LOG.md – AI ашигласан тэмдэглэл

6. Шаардлага ба хэрэгжүүлсэн функцүүд

* Struct: struct Student
* Functions: addStudent(), displayStudents() болон бусад функцүүд
* Switch: Үндсэн цэс
* String functions: strcmp(), strcpy()
* Search: searchStudent(), searchByName()
* Sorting: sortStudents()
* Recursion: calculateTotalGPA()
* File handling: saveStudents(), loadStudents()
Khulan
