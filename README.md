Project Overview: This application was built with the purpose of cooperating two classes, one for "Sections" and one for
"Courses". A section object holds an individual sections grade statistics, including averages and more. Its organized one 
row per student, one column per grading item. A course object maintains the array which is dynamically allocated to hold pointers to
section objects. The program is built to handle courses and sections of any size at runtime, due to its dynamic nature. The 
program also ensures proper memory managment by including a customer destructor, deep copy operator, copy-constructor, and overloaded
assignment operator. The problem that this project attempts to solve is "how can we develop and application to generate statistical data 
on college courses and their grades?"
Key features: 1. Dynamic resizable storage 2. Section-level averages 3. Course-level averages 4. Section/Course management 5. Random simulation
6. Custom Test class
Technologies Used: Language: C++, Compiler: g++, Memory checker: Valgrind, IDE/Editor: VS code
Project Files: course.h, course.cpp, mytest.cpp, driver.cpp, driver.txt
How to Compile and Run: git clone https://github.com/Tnwokike/2D-list-of-course-grades.git
cd 2D-list-of-course-grades
Samnple Output(Test cases):
Testing Section default constructor (empty object)............ PASSED
Testing Section alternative constructor (normal case)......... PASSED
Testing Section alternative constructor (negative sizes)...... PASSED
Testing Section copy constructor (normal case)................ PASSED
Testing Section copy constructor (empty object)............... PASSED
Testing Section assignment operator (normal case)............. PASSED
Testing Section assignment operator (self-assignment)......... PASSED
Testing Section studentAverage() (normal case)................ PASSED
Testing Course insertSection() (normal case).................. PASSED
Testing Course insertSection() (duplicate ID)................. PASSED
Testing Course removeSection() (normal case).................. PASSED
Testing Course courseAverage() (normal case).................. PASSED
My Contribution: This project was completed as apart of CMSC 341: Data Structures courses, and my job was to impliment the required functions
within the source file, some of these functions included: studentAverage, testAverage, classAverage, courseAverage, removeSection
Challenges: The hardest part of this project was accounting for any memory leaks and ensuring the deallocation of any initialized objects.
Author: Tobe Nwokike
