
# Test Cases – GPA Student Management System

## Test 1: Оюутан нэмэх

Input:
- ID = 1001
- Name = Khulan
- Course count = 5
- Course scores = 96, 97, 91, 96, 97
- Credits = 3, 3, 3, 3, 3

Expected: Student added successfully. GPA is calculated as 4.00.

Result: PASS

## Test 2: Дүнгийн хуудас харах

Input: Menu = 2

Expected: Student ID, name, course names, scores, credits and overall GPA are displayed.

Result: PASS

## Test 3: ID-аар хайх

Input: ID = 1001

Expected: Student found and grade sheet is displayed.

Result: PASS

## Test 4: Байхгүй ID хайх

Input: ID = 9999

Expected: Student not found.

Result: PASS

## Test 5: Буруу хичээлийн оноо оруулах

Input: Course score = 105

Expected: Invalid score!

Result: PASS

## Test 6: GPA-аар эрэмбэлэх

Input: Menu = 5

Expected: Students are sorted by GPA in descending order.

Result: PASS

## Test 7: Дундаж GPA бодох

Input: Menu = 6

Expected: Average GPA is displayed.

Result: PASS

## Test 8: Хадгалж гарах

Input: Menu = 0

Expected: Data saved successfully.

Result: PASS

## Test 9: Дахин ажиллуулж мэдээлэл ачаалах

Input: Restart program, then Menu = 2

Expected: Previously saved student information is loaded.

Result: PASS

## Test Summary

All 9 test cases were executed and passed successfully.
