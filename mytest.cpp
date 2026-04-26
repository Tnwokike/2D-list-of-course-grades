//Test file
//Tobe Nwokike
#include <iostream>
#include "course.h"
using namespace std;
const char * FAIL_STATEMENT = "*****TEST FAILED: ";
const char * PASS_STATEMENT = "     TEST PASSED: ";
class Tester{
    public:
    bool testcourseConstructor();
    bool testaltcourseConstructor();
    bool testcourseDestructor();
    bool testinsertSection();
    bool testaltinsertSection();
    bool testremoveSection();
    bool testcourseAverage();
    bool testgetSection();
    bool testSectionConstructor();
    bool testAltSectionConstructor();
    bool testSectionDestructor();
    bool testsimulateData();
    bool teststudentAverage();
    bool testtestAverge();
    bool testclassAverage();
    bool testassignmentOperator();
    bool testcopyConstructor();
};
bool Tester::testcourseConstructor() {
    bool allPassed = true;
    // Function: Course::Course (Default Constructor)
    // Normal Case: Creating a Course using the default constructor.
    Course course1; 
    if (course1.m_course != nullptr && course1.m_numSections != 0 && course1.m_maxNumSections != 0) { //ensure all the values are default
        allPassed=false;
    }
    // Function: Course::Course (Default Constructor)
    // Error Case: Course is initialized with  an invalid value 
    // Expected result: Default constructor should still initialize to default values.
    Course course3=2;  
    if (course3.m_course != nullptr && course3.m_numSections != 0 && course3.m_maxNumSections != 0) {
        allPassed=false;
    }
    return allPassed;
}
bool Tester::testaltcourseConstructor() {
    bool allPassed = true;
    // Function: Course::Course (Alternative Constructor)
    // Normal Case: Creating a Course with a valid maxNumSections value.
    Course course1(5);  
    if (course1.m_maxNumSections == 5 && course1.m_numSections == 0) {
        for (int i = 0; i < 5; i++) {
            if (course1.m_course[i] != nullptr) {
                allPassed = false;
            }
        }
    // Function: Course::Course (Alternative Constructor)
    // Edge Case: Creating a Course with 0 maxNumSections.
    // Expected result: course should be valid
    Course course2(0);  
    if (course2.m_maxNumSections == 0 && course2.m_numSections == 0) {
        allPassed=true;
    } else {
        allPassed = false;
    }
    // Function: Course::Course (Alternative Constructor)
    // Error Case: Creating a Course with a negative maxNumSections .
    // Expected result: should ignore the value and initialize to default
    Course course3(-5);  
    if (course3.m_maxNumSections == 0) {
        allPassed=true;
    } else {
        allPassed = false;
   }
}
return allPassed;
}
bool Tester::testinsertSection() {  
    bool allPassed = true;  
    // Function: Course::insertSection
    // Normal Case: Inserting a valid section into an empty course.
    // Expected result: The section will be successfully inserted.
    Course c(2);
    Section* section1 = new Section(1, "Mr Brown", 4, 20);
    if (!c.insertSection(1,"Mr Brown",4,20)) {
        allPassed = false;
    }
    // Function: Course::insertSection
    // Error Case: Inserting a section with a duplicate ID.
    // Expected result: The function should fail.
    if (c.insertSection(1, "Mr Brown", 4, 20)) {  
        allPassed = false;
    }
    return allPassed;  
}
bool Tester::testaltinsertSection() {  
    bool allPassed = true;  
    // Function: Course::insertSection
    // Normal Case: Inserting a valid section into an empty course.
    Course c(3); 
    Section* section1 = new Section(1, "Mr. Brown", 4, 20);
    if (!c.insertSection(section1)) {
        allPassed = false;
    }
    // Function: Course::insertSection
    // Edge Case: Inserting a section when the course is at maximum capacity.
    Section* section2 = new Section(2, "Mr. Sims", 5, 25);
    Section* section3 = new Section(3, "Mr. Jones", 2, 20);
    Section* section4 = new Section(4, "Ms. Grey", 3, 15); // this should fail
    c.insertSection(section2);
    c.insertSection(section3);

    if (c.insertSection(section4)) {
        allPassed = false;
    }
    return allPassed;
}
bool Tester::testcourseDestructor() {
    bool allPassed = true;
    // Function: Course::~Course
    // Normal Case: Deleting a Course with allocated sections.
    // Expected result: section should be deallocated without leaks.
    Course* course1 = new Course(3);
    Section *sec= new Section(1, "Mr. George", 2, 10);
    course1->insertSection(1, "Mr. George", 2, 10);
    delete course1; 
    // Edge Case: Deleting a Course with no sections
    // Expected result: should exit the program without leaks.
    Course* course2 = new Course(0);
    delete course2; 
    
    return allPassed;
}
bool Tester::testremoveSection() {
    bool allPassed = true;  
    // Function: Course::removeSection
    // Normal Case: Removing an existing section.
    // Expected result: The section should be removed.
    Course c(1);
    Section* section1 = new Section(1, "Mr Brown", 3, 30);
    Section* section2 = new Section(2, "Mr Peter", 3, 25);
    c.insertSection(section1);    
    if (!c.removeSection(1)) {  
        allPassed = false;
    }
    // Function: Course::removeSection
    // Error Case: Removing a non-existent section.
    // Expected result: The removal should fail if the section does not exist.
    if (c.removeSection(4)) {  
        allPassed = false;
    }
    return allPassed; 
}
bool Tester::testcourseAverage() {
    bool allPassed = true;  
    // Function: Course::courseAverage
    // Normal Case: Calculating course average with valid sections.
    // Expected result: The course average should be correctly claculated.
    Course c(2);
    Section* section1 = new Section(1, "Mr Blue", 2, 10);
    Section* section2 = new Section(2, "Mr James", 3, 20);
    section1->simulateData();
    section2->simulateData();
    c.insertSection(section1);
    c.insertSection(section2);
    double average = c.courseAverage();
    if (average > 0) {
        allPassed=true;
    } else {
        allPassed = false;
    }
    // Function: Course::courseAverage
    // Edge Case: Calculating course average with no sections.
    // Expected result: The average should return 0.0 when there are no sections.
    c.removeSection(1);
    c.removeSection(2); 
    double average1 = c.courseAverage();
    if (average1 == 0.0) {
       allPassed=true;
    } else {
        allPassed = false;
    }
    return allPassed;  
}
bool Tester::testgetSection() {
    bool allPassed = true;
    // Function: Course::getSection
    // Normal Case: Retrieving a valid section by its ID.
    // Expected result: The section should be returned correctly.
    Course c(3);
    Section* section1 = new Section(1, "Ms Grey", 2, 30);
    Section* section2 = new Section(2, "Mrs Beth", 3, 20);
    c.insertSection(section1);
    c.insertSection(section2);
    if (c.getSection(1)) {
      allPassed=true;
    } else {
        allPassed = false;
    }
    // Function: Course::getSection
    // Edge Case: Attempting to retrieve a section that doesn't exist.
    // Expected result: The function should return nullptr 
    if (!c.getSection(4)) {  
        allPassed=true;
    } else {
        allPassed = false;
    }
    return allPassed;
}
bool Tester::testSectionConstructor() {
    bool allPassed = true;
    // Function: Section::Section
    // Normal Case: Create a default section object with default values
    // Expected result: Correctly creates a default section object
    Section sec;
    if (sec.m_instructor == "Unknown" && sec.m_sectionID == 1 &&
        sec.m_numStudents == 0 && sec.m_numGradingItems == 0 &&
        sec.m_section == nullptr) {
       allPassed=true; 
    } else {
        allPassed = false;
    }
// Function: Section::Section
// Error Case: Ensuring default constructor initializes correctly
// Expected Result: The object should have default values and no memory leaks
Section sec3;
Section sec4;
if (&sec3 == &sec4) {
    allPassed=false;
}
 return allPassed;
}
bool Tester::testAltSectionConstructor() {
    bool allPassed = true;
    // Function: Section::Section (Parameterized Constructor)
    // Normal Case: Creating a section with valid inputs.
    // Expected result: The section is initialized with the values.
    Section sec(101, "Mrs. Smith", 5, 3);
    if (sec.m_sectionID == 101 && sec.m_instructor == "Mrs. Smith" &&
        sec.m_numGradingItems == 5 && sec.m_numStudents == 3) {
        allPassed=true;
    } else {
        allPassed = false;
    }
    // Function: Section::Section (Parameterized Constructor)
    // Edge Case: Creating a section with zero students and zero grading items.
    // Expected result: The section should be created but no dynamic allocation
    Section sec1(102, "Dr. Jones", 0, 0);
    if (sec1.m_numGradingItems == 0 && sec1.m_numStudents == 0 && sec1.m_section == nullptr) {
        allPassed=true;
    } else {
        allPassed = false;
    }
    // Function: Section::Section (Parameterized Constructor)
    // Error Case: Attempting to create a section with negative values
    // Expected result: function should give default values
    Section secwrong(-1, "Mr. Wrong", -6, -11);
    if (secwrong.m_numStudents == 0 && secwrong.m_numGradingItems == 0) {
        allPassed=true;
    } else {
        allPassed = false;
    }
    return allPassed;
}
bool Tester::testsimulateData() {
    bool allPassed = true;  
    // Function: Section::simulateData
    // Normal Case: Populating a section with random grades
    Section sec(1, "Mr. Tobe", 3, 4); // 3 grading items, 4 students
    sec.simulateData();

    for (int i = 0; i < sec.m_numStudents; i++) {
        for (int j = 0; j < sec.m_numGradingItems; j++) {
            if (sec.m_section[i][j] < 0 || sec.m_section[i][j] > 100) {
                allPassed = false;
            }
        }
    }
    // Function: Section::simulateData
    // Edge Case: Simulating data for an empty section 
    Section sec2(2, "Ms. Grey", 0, 4); 
    Section sec3(3, "Mr. White", 3, 0); 

    sec2.simulateData();
    sec3.simulateData();

    
    if (sec2.m_section != nullptr || sec3.m_section != nullptr) {
        allPassed = false;
    }

    return allPassed;
}
bool Tester::testSectionDestructor() {
    bool allPassed = true;
    // Function: Section::~Section (Destructor)
    // Normal Case: Deleting a properly initialized section.
    Section* sec = new Section(201, "Ms. Jane", 3, 2);
    delete sec;
    // Edge Case: Deleting a section with zero students and grading items.
    Section* sec1 = new Section(202, "Ms. Elizabeth", 0, 0);
    delete sec1;

    return allPassed;
}
bool Tester::teststudentAverage() {
    bool allPassed = true;  
    // Function: Section::studentAverage
    // Normal Case: Calculating the average for a valid student.
    Section sec(1, "Ms. Pots", 3, 2); 
    sec.m_section[0][0] = 80; 
    sec.m_section[0][1] = 70; 
    sec.m_section[0][2] = 85; 

    if (sec.studentAverage(0) == 78.33) { 
        allPassed=true;
    } else {
        allPassed = false;
    }
    // Function: Section::studentAverage
    // Edge Case: Student index out of bounds
    // Expected result: Function should return 0.0
    if (sec.studentAverage(3) == 0.0) {
        allPassed=true;
    } else {
        allPassed = false;
    }

    return allPassed;
}
bool Tester::testtestAverge() {
    bool allPassed = true;  
    // Function: Section::testAverage
    // Normal Case: Calculating the average for a valid test
    Section sec(1, "Ms. Peters", 1, 3); 
    sec.m_section[0][0] = 80; 
    sec.m_section[1][0] = 90; 
    sec.m_section[2][0] = 85; 

    if (sec.testAverage(0) != 85.0) {
        allPassed = false;
    }

    // Function: Section::testAverage
    // Edge Case: if index out of bounds
    // Expected result: Function should return 0.0
    if (sec.testAverage(3) != 0.0) {  
        allPassed = false;
    }

    return allPassed;
}
bool Tester::testclassAverage() {
    bool allPassed = true;  
    // Function: Section::classAverage
    // Normal Case: Calculating the class average for a valid section.
    Section sec(1, "Ms. Julian", 3, 3); 
    sec.m_section[0][0] = 80;
    sec.m_section[1][0] = 90;
    sec.m_section[2][0] = 85;
    sec.m_section[0][1] = 70;
    sec.m_section[1][1] = 75;
    sec.m_section[2][1] = 80;

    if (sec.classAverage() == 80.0) {
        allPassed=true;
    } else {
        allPassed = false;
    }
    // Function: Section::classAverage
    // Edge Case: No students or no grading items
    // Expected result: Function should return 0.0
    Section secfault(2, "Mr. Brown", 0, 2); 
    if (secfault.classAverage() == 0.0) {
    } else {
        allPassed = false;
    }
    Section secfault2(2, "Mr. Smith", 3, 0);
    if (secfault2.classAverage() == 0.0) {
        allPassed=true;
    } else {
        allPassed = false;
    }

    return allPassed;
}
bool Tester::testassignmentOperator() {
    bool allPassed = true;  
    // Function: Section::operator= (Assignment Operator)
    // Normal Case: Assigning one section to another.
    Section sec1(1, "Ms. Pots", 3, 3);
    sec1.m_section[0][0] = 80;
    sec1.m_section[1][0] = 90;
    sec1.m_section[2][0] = 85;
    sec1.m_section[0][1] = 70;
    sec1.m_section[1][1] = 75;
    sec1.m_section[2][1] = 80;
    Section sec2(2, "Mr. Smith", 2, 2); //initialize a seperate object
    sec2 = sec1;
    for (int i = 0; i < sec2.m_numGradingItems; i++) {
        for (int j = 0; j < sec2.m_numStudents; j++) {
            if (sec2.m_section[i][j] != sec1.m_section[i][j]) { //ensure they have the same values
                allPassed = false;
            }
        }
    }
    // Function: Section::operator= (Assignment Operator)
    // Edge Case: Assigning a section with zero students or grading items.
    Section secempty(2, "Mr. Brown", 0, 2);
    Section secempty1(3, "Ms Halle", 3, 3);
    secempty1=secempty;

    if (secempty1.m_numGradingItems == 0 && secempty1.m_numStudents == 2) {
        allPassed=true;
    } else {
        allPassed = false;
    }

    return allPassed;
}
bool Tester::testcopyConstructor() {
    bool allPassed = true;  
    // Function: Section::Section (Copy Constructor)
    // Normal Case: Copying from one section to another.
    Section sec1(1, "Ms. Pots", 3, 3); 
    sec1.m_section[0][0] = 80; 
    sec1.m_section[1][0] = 90; 
    sec1.m_section[2][0] = 85; 
    
    Section sec2 = sec1; //Initialize a new objecvt based on the old one
    for (int i = 0; i < sec2.m_numGradingItems; i++) {
        for (int j = 0; j < sec2.m_numStudents; j++) {
            if (sec2.m_section[i][j] != sec1.m_section[i][j]) { //ensure that all the values are the same
                allPassed = false;
            }
        }
    }
    // Function: Section::Section (Copy Constructor)
    // Edge Case: Copying a section with zero students or test.
    Section sec3(2, "Mr. Brown", 0, 2); 
    Section sec4 = sec3;  // initialize new object based on the old one
    if (sec4.m_numGradingItems == 0 && sec4.m_numStudents == 2) {
    } else {
        allPassed = false;
    }
  
    return allPassed;
}

int main(){
Tester test; //Create test object
if(test.testinsertSection()){
cout << PASS_STATEMENT << "insertSection(): Succesfully Insersts sections" << endl; 
    } else {
        cout << FAIL_STATEMENT << "insertSection(): Failed to insert valid section" << endl;
    }
if (test.testremoveSection()){

cout << PASS_STATEMENT << "removeSection(): Succesfully removes sections" << endl; 
    } else {
        cout << FAIL_STATEMENT << "removeSection(): Failed to remove valid section" << endl;
    } 
if (test.testcourseAverage())
{
cout << PASS_STATEMENT << "courseAverage: Succesfully returns average of course" << endl; 
}
    else {
        cout << FAIL_STATEMENT << "courseAverage(): Failed to find average of course" << endl;
    } 
if (test.testgetSection())
{
cout << PASS_STATEMENT << "getSection(): Succesfully returns section of choice" << endl; 
}
else{
    cout << FAIL_STATEMENT << "getSection(): Failed to find section of choice" << endl; 
}
if (test.testSectionConstructor())
{
cout << PASS_STATEMENT << "Section::Section(): Succesfully creates valid section" << endl; 
} 
else{
    cout << FAIL_STATEMENT << "Section::Section(): Failed to create valid sections" << endl;  
}
if (test.testAltSectionConstructor())
{
cout << PASS_STATEMENT << "Section parameter constructor(): Succesfully creates valid section" << endl;  
}
else{
    cout << FAIL_STATEMENT << "Section parametr constructor(): Failed to create valid sections" << endl;
}
if (test.testSectionDestructor())
{
cout << PASS_STATEMENT << "Section Destructor(): Succesfully deallocates sections" << endl;  
}
else{
    cout << FAIL_STATEMENT << "Section Destructor(): Failed to deallocates sections" << endl;
}
if (test.teststudentAverage())
{
cout << PASS_STATEMENT << "studentAverage(): Succesfully calculates student average" << endl; 
}
else{
    cout << FAIL_STATEMENT << "studentAverage(): Failed to calculate student average" << endl;
}
if (test.testtestAverge())
{
cout << PASS_STATEMENT << "testAverage(): Succesfully calculates test average" << endl; 
}
else{
    cout << FAIL_STATEMENT << "testAverage(): Failed to calculate test average" << endl; 
}

if (test.testclassAverage())
{
cout << PASS_STATEMENT << "classAverage(): Succesfully calculates class average" << endl;  
}
else{
    cout << FAIL_STATEMENT << "classAverage(): Failed to calculate class average" << endl;
}

if (test.testassignmentOperator())
{
cout << PASS_STATEMENT << "Assignment operator Succesfully assigns object" << endl; 
}
else{
    cout << FAIL_STATEMENT << "Assignment operator Failed to assign objects" << endl;
}

if (test.testcopyConstructor())
{
cout << PASS_STATEMENT << "Copy constructor Succesfully copies object" << endl;
}
else{
    cout << FAIL_STATEMENT << "Copy constructor Failed to copy objects" << endl;
}
if (test.testcourseConstructor())
{
cout << PASS_STATEMENT << "Course constructor Succesfully creates course" << endl;
}
else{
    cout << FAIL_STATEMENT << "Course constructor Failed to create course" << endl;
}
if (test.testaltcourseConstructor())
{
cout << PASS_STATEMENT << " Alt Course constructor Succesfully creates course" << endl;
}
else{
    cout << FAIL_STATEMENT << "Alt Course constructor Failed to create course" << endl;
}
if (test.testcourseDestructor())
{
cout << PASS_STATEMENT << "Course destructor Succesfully deallocates course" << endl;
}
else{
    cout << FAIL_STATEMENT << "Course desstructor Failed to deallocate courses" << endl;
}
if (test.testsimulateData())
{
cout << PASS_STATEMENT << "Simulate Data Succesfully supplies data" << endl;
}
else{
    cout << FAIL_STATEMENT << "Simulate Data Failed to supply data" << endl;
}
if (test.testaltinsertSection())
{
    cout << PASS_STATEMENT << "Alternatve insert section Succesfully inserts section" << endl;
}
else{
    cout << FAIL_STATEMENT << "Alt insert section Failed to insert section" << endl;
}
    return 0;
}