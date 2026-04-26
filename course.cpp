// UMBC - CMSC 341 - Spring 2025 - Proj0
// Tobe Nwokike - course.cpp
#include "course.h"
Course::Course(){
    m_course=nullptr; // Set to dafault values
    m_numSections=0;
    m_maxNumSections=0;

}
Course::Course(int maxNumSections) {
    
    m_maxNumSections = (maxNumSections > 0) ? maxNumSections : 0; //Ensure the maximun number is positive

    m_numSections = 0; // Set to default value
    m_course = new Section*[m_maxNumSections];// Initialize the course

    for (int i = 0; i < m_maxNumSections; i++) {
        m_course[i] = nullptr;
    }
}

Course::~Course(){

    if (m_course!=nullptr){ // ensure the course isnt already empty
        for (int i = 0; i < m_numSections; i++) // deallocate the course
        {
            delete m_course[i];
        }
        delete [] m_course;
    }
    
}
bool Course::insertSection(int ID, string instructor, int numItems, int numStudents){
    Section *section = new Section(ID,instructor,numItems,numStudents); //Initialize a pointer to a new section
    if (m_course==nullptr)
    {  
         m_course = new Section*[DEFNUMSECTIONS]; // allocate memory if empty
    }
        
    if (m_numSections==m_maxNumSections)
    {
        return false; //return false if full
    }
    
    for (int i = 0; i < m_numSections; i++) {
    if (m_course[i] != nullptr && m_course[i]->m_sectionID == ID) { //return false if duplicate id
        return false;
    }
    }

    if (section->m_numStudents<1 || section->m_numGradingItems<1)
    {
       cout<<"Not data to be inserted";// return false if 0 students or 0 tests
       return false;
    }
    m_course[m_numSections]=section; // insert new section
    m_numSections++;// incriment the size
        
    
    return true;
    
    
}
bool Course::insertSection(Section * & aSection){
  if (m_course==nullptr) 
    {  
        m_course = new Section*[DEFNUMSECTIONS]; //if empty allocate the memory
    }

    if (aSection->m_numStudents<1 || aSection->m_numGradingItems<1)
    {
       
       return 0.0; //return 0.0 if 0 students or 0 tests
    }
    
    for (int i = 0; i < m_numSections; i++) 
    {
        if (m_course[i]->m_sectionID==aSection->m_sectionID)
        {
            return false; // return false if there is a duplicate id
        }
        
    }

    if (m_numSections==m_maxNumSections) //ensure the course is not full
    {
        return false;
    } 
   if (aSection == nullptr || aSection->m_section == nullptr) {
    return false;
    }

    m_course[m_numSections]=aSection; // insert that new pointer
    m_numSections++;//incriment the size
    return true;
    
}
bool Course::removeSection(int sectionID) {
    if (m_course == nullptr || m_numSections == 0) {
        return false;  // return false if no sections
    }
    for (int i = 0; i < m_numSections; i++) {
        if (m_course[i] != nullptr && m_course[i]->m_sectionID == sectionID) {
            delete m_course[i];    
            m_course[i] = nullptr; //delete the course at the specified ID

            // Shift remaining sections to fill the gap
            for (int j = i; j < m_numSections - 1; j++) {
                m_course[j] = m_course[j + 1];
            }

            m_course[m_numSections - 1] = nullptr; 
            m_numSections--; // Decrease the section count
            
            return true;  
        }
    }
    return false; 
}



double Course::courseAverage() {
    double total = 0.0;
    double count = 0.0;
    if (m_course == nullptr || m_numSections == 0) {
        return 0.0;  // No sections or uninitialized course
    }
    for (int i = 0; i < m_numSections; i++) {
        if (m_course[i] == nullptr || m_course[i]->m_numStudents == 0) {
            return 0.0;  
        }
        total += m_course[i]->classAverage(); // Incriment the average of each class to the total
        count++;// incriment the count divisor
    }
    if (count == 0) {
        return 0.0;  
    }
    return total / count;//return the average
}

Section * Course::getSection(int sectionID) const{
    if (m_numSections==0){
       return nullptr; //return nullptr if no sections
    }
    
    for (int i = 0; i < m_numSections; i++)
    {
        if (m_course[i]->m_sectionID==sectionID)
        {
            return m_course[i]; //return the specified section
        }
        
    }
   return nullptr; //If section is not found
}
Section::Section(){ //initialize default values
    m_numStudents=0;
    m_numGradingItems=0;
    m_sectionID=1;
    m_instructor="Unknown";
    m_section=nullptr; 
}
Section::Section(int ID, string instructor, int items, int students) {
    m_sectionID = ID;
    m_instructor = instructor;
    
    m_numGradingItems = (items >= 0) ? items : 0; //ensure test are positive
    m_numStudents = (students >= 0) ? students : 0;// ensure students are positive

    if (m_numStudents > 0 && m_numGradingItems > 0) {
        m_section = new double*[m_numStudents]; 
        for (int i = 0; i < m_numStudents; i++) {
            m_section[i] = new double[m_numGradingItems]; 
        }
    } else {
        m_section = nullptr;
    }
}


Section::~Section() {
    clear(); // call clear function
}

void Section::clear(){
    if (m_section != nullptr) {  // ensure section isnt already empty
        for (int i = 0; i < m_numStudents; i++) {
            delete[] m_section[i];
        }
        delete[] m_section;  //delete section
        m_section = nullptr;  
    }
    //reinitialize member vriable
    m_numStudents = 0; 
    m_numGradingItems = 0;
}


void Section::simulateData() {
    
    if (m_section == nullptr || m_numStudents == 0 || m_numGradingItems == 0) {// ensure there is memory already allocated
        return;  
    }

    Random rand(0, 100, UNIFORMINT); //create random object

    for (int i = 0; i < m_numStudents; i++) {
        for (int j = 0; j < m_numGradingItems; j++) {
            m_section[i][j] = rand.getRealRandNum();  // populate the section with random numbers
        }
    }
}
double Section::studentAverage(int student) {
    if (student >= m_numStudents) {
        return 0.0; //return 0 if the index is out of bounds
    }

    double total = 0.0;
    for (int i = 0; i < m_numGradingItems; i++) {
        total += m_section[student][i];  // incriment the student into the total varibale
    }

    if (m_numGradingItems == 0) {
        return 0.0;  // return 0 if there are no tests
    }

    return total / m_numGradingItems;  // Return average of the student's grades
}

double Section::testAverage(int test) {
    if (test >= m_numGradingItems || m_numStudents == 0 || m_numGradingItems == 0) { // ensure valid index and memory 
        return 0.0;
    }
    
    double total = 0.0;
    double count = 0.0;

   
    for (int i = 0; i < m_numStudents; i++) {
        total += m_section[i][test];  // incriment the test into total variable
        count++;  // incriment cound
    }
    
    return total / count; //return average
}

double Section::classAverage() {
    if (m_numGradingItems == 0 || m_numStudents == 0) {
        return 0.0; // return 0 if 0 students/test
    }
    double total = 0.0;
    double count = 0.0;
    for (int i = 0; i < m_numStudents; i++) {
        for (int j = 0; j < m_numGradingItems; j++) {
            total += m_section[i][j]; //incriment all items to total
            count++;// incriment count
        }
    }

    return total / count;  // return average
}

Section::Section(const Section& rhs) {
    m_numStudents = rhs.m_numStudents; //copy all member variable
    m_numGradingItems = rhs.m_numGradingItems;
    m_sectionID = rhs.m_sectionID;
    m_instructor = rhs.m_instructor;

    
    m_section = new double*[m_numStudents]; //allocate new section
    for (int i = 0; i < m_numStudents; i++) {
        m_section[i] = new double[m_numGradingItems];
    }

    for (int i = 0; i < m_numStudents; i++) { //copy the values from existing section
        for (int j = 0; j < m_numGradingItems; j++) {
            m_section[i][j] = rhs.m_section[i][j];
        }
    }
}


const Section& Section::operator=(const Section& rhs) {
    if (this == &rhs) {
        return *this;  // Self-assignment check
    }

    
    if (m_section != nullptr) {
        for (int i = 0; i < m_numStudents; ++i) { //delete existing section
            delete[] m_section[i];
        }
        delete[] m_section;
    }

    
    m_numStudents = rhs.m_numStudents; //copy member variables
    m_numGradingItems = rhs.m_numGradingItems;
    m_sectionID = rhs.m_sectionID;
    m_instructor = rhs.m_instructor;

    m_section = new double*[m_numStudents]; //allocate new section
    for (int i = 0; i < m_numStudents; ++i) {
        m_section[i] = new double[m_numGradingItems];
    }

 
    for (int i = 0; i < m_numStudents; ++i) { //copy the data
        for (int j = 0; j < m_numGradingItems; ++j) {
            m_section[i][j] = rhs.m_section[i][j];
        }
    }

    return *this; 
}

void Section::dump(){
    if (m_numGradingItems > 0 && m_numStudents > 0 && m_section != nullptr){
        cout << setw(8) << "        ";
        for (int a=1;a<=m_numGradingItems;a++)
            cout << setw(8) << "Test" << a;
        cout << endl;
        for (int i=1;i <= m_numStudents;i++){
            cout << setw(8) << "Student" << i << " ";
            for (int j=1;j<=m_numGradingItems;j++){
                cout << setw(8) << m_section[i-1][j-1] << " ";
            }
            cout << endl;
        }
    }
}