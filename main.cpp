#include <iostream>
#include <string>
#include <fstream>
#include <vector>

using namespace std;

struct Course {
    vector<string> preReqs;
    string courseName;
    string courseID;
};


string getFileName() {//Gets the file name from the user. Concatenates ..// to the front of the string since that is how I keep my files for projects.
    string fileName;

    cout << "Please enter your file name here: ";
    cin >> fileName;

    string extension = fileName.substr(fileName.find_last_of(".") + 1);//Captures the last but of the file name, this prevents incorrect types from being entered.

    if (extension != "csv") {
        cout << "An incompatible file type was extered : " << extension << endl << "Please try again." << endl;
        return getFileName();
    }

    return fileName;
    //return "..//" + fileName;
}

fstream openFile(string fileName) {//Opens a file
    //cout << "Trying to open file"<< endl;
    try {
        fstream file = fstream(fileName);
        if (file.is_open()) {
            //cout << fileName << " opened successfully!" << endl;
            return file;
        }else {
            cout << fileName << " was unsuccessful in opening: " << endl;
            fileName = getFileName();
            fstream file = fstream(fileName);
            return file;
        }
    }catch (exception &e){
        cout << fileName << " was unsuccessful in opening: " << e.what() << endl;
    }
}

void closeFile(fstream &file) {//closes a file.
    file.close();
}

int countCs(string line) {//Used to count the number of commas in a line.
    int count = 0;
    for (int i = 0; i < line.length(); i++) {
        if (line[i] == ',') {
            count++;
        }
    }
    return count;
}

bool hasIDandName(string line) {//Checks for a line of string having a minimum of two values with a comma separating them.
    string value;
    vector<string> values;
    for (int i = 0; i < line.length(); i++) {
        if (line[i] != ',') {
            value += line[i];
        }else {
            values.push_back(value);
            if (values.size() == 2) {//when two values are found, returns true since the minimum has been met.
                return true;
            }
            value = "";
        }
    }
    return false;//Minimum has not been met.
}

Course getCourse(string line) {//Takes a line from the file and parses it into a Course Struct.
    string value;
    vector<string> values;
    for (int i = 0; i < line.length(); i++) {//Loops through the line.
        if (line[i] != ',') {//When non-comma values are found, they are concatenated to the value string.
            value += line[i];
            //cout << value << endl;
        }else {//For when a comma is encountered.
            if (value != "") {//If value is not empty
                //cout << "values pushing back: " << value << endl;
                values.push_back(value);
                value = "";
            }
        }
        if (i == line.length() - 1 && value != "") {//If end of the string is found, this checks that value is not empty and appends it to the end of values.
            if (value != "") {
                //cout << "values pushing back: " << value << endl;
                values.push_back(value);
                value = "";
            }
        }
    }
    Course course;
    course.courseID = values[0];
    course.courseName = values[1];
    for (int i = 2; i < values.size(); i++) {
        course.preReqs.push_back(values[i]);
    }
    return course;
}

void loadFile(fstream &file, vector<Course> &courses) {//Loads the information on the file into the data structure.
    string line;
    while (!file.eof()) {//Continues until end of file is reached.
        getline(file, line);//sets line of file into line variable.
        if (int count = countCs(line) < 1) {//Used to omit lines in the file that do not have at least one comma. Used to test/visualize data.
            //cout << line;
            //cout << " : Course Input was not valid! Moving on!" << endl;
        }else {
            if (!hasIDandName(line)) {//Checks that the input does not have one character past the first comma. Used to omit the entry. Used to test/visualize data.
                //cout << "Minimum Course ID and Course Name was not met! Moving on!" << endl;
            }else {
                courses.push_back(getCourse(line));//If line have a minimum of one comma and a value following that comma, the entry can exist.
            }
        }
    }
}

void printCoursesWPreReqs(vector<Course> courses) {//Will loop through all courses and print their information as well as any pre-requisites they have.
    for (int i = 0; i < courses.size(); i++) {
        Course course = courses[i];
        cout << "ID: " << course.courseID << " Name: " << course.courseName << endl;
        if (course.preReqs.size() > 0) {//If the course has a pre-requisite.
            cout << "Prerequisites: ";
            for (int j = 0; j < courses[i].preReqs.size(); j++) {
                cout << " ID: " << course.preReqs[j];
            }
            cout << endl;
        }
    }
}

void printCourses(vector<Course> courses) {//Will loop through stored courses and print their basic information to the user.
    for (int i = 0; i < courses.size(); i++) {
        Course course = courses[i];
        cout << course.courseID << ", " << course.courseName << endl;
    }
}

string IDtoUpper(string ID) {
    char c;
    for (int i = 0; i < ID.length(); i++) {//Loops through the string to uppercase any lowercase letters.
        c = toupper(ID[i]);
        ID[i] = c;
    }
    return ID;
}

void printFile(fstream file) {//Prints the contents of the file, used for visualizing information.
    string contents;
    vector<Course> courses;

    while (!file.eof()) {
        getline(file, contents);
        cout << contents << endl;
    }
}

void searchAndPrint(vector<Course> courses) {//The Search function for looking for a specific courseID.
    string courseID;
    cout << "What course do you want to know about? ";
    cin >> courseID;
    bool found = false;

    courseID = IDtoUpper(courseID);//Makes call to a function that will uppercase all of the lowercase values.

    for (int i = 0; i < courses.size(); i++) {
        if (courses[i].courseID == courseID) {//If the course matches
            found = true;
            cout << courses[i].courseID << ", " << courses[i].courseName << endl;
            if (courses[i].preReqs.size() > 0) {//Continue if course has pre-requisites.
                cout << "Prerequisites: ";
                for (int j = 0; j < courses[i].preReqs.size(); j++) {
                    cout << courses[i].preReqs[j];
                    if (j < courses[i].preReqs.size() - 1) {
                        cout << ", ";
                    }
                }
                cout << endl;
            }
        }
    }
    if (!found) {
        cout << "I am sorry, but the course you entered is not in our system." << endl;
    }
}

int printMenu(int choice) {//A recursive function that will output the menu while the user enters their choice. Continues until a valid selection is made.
    cout << endl;

    cout << "1. Load Data Structure." << endl;
    cout << "2. Print Course List." << endl;
    cout << "3. Print Course." << endl;
    cout << "9. Exit" << endl;

    cout << endl;

    cout << "What would you like to do?  ";

    while (!(cin >> choice)) {//Protects against noninteger values from being entered.
        cout << "An improper input has been received. Please try again." << endl;
        cin.clear();
        cin.ignore(100, '\n');
        choice = printMenu(choice);
        break;
    }
    while (!((choice >= 1 || choice <= 3) || choice == 9)) {//Once a valid integer has been entered, it is checked for proper range.
        cout << "Loop for choice in range" << endl;
        cout << choice << " is not a valid option. Please try again." << endl;
        choice = printMenu(choice);
    }
    return choice;
}

void sortCourses(vector<Course> &courses) {//Sorts Courses by ID from Lowest to Highest values.
    Course swapCourse;
    int index = 0;
    int subIndex = 1;
    if (courses.size() > 2) {//More than two values requires a more complicated loop system. Protects against a pointer exception
        while (index < courses.size() - 1) {
            //cout << "In first loop" << endl;
            Course currCourse = courses[index];
            while (subIndex < courses.size()) {
                //cout << "In second loop: Courses size: " << courses.size() << "Index : " << index << "subIndex : " << subIndex << endl;
                if (currCourse.courseID > courses[subIndex].courseID) {
                    //cout << "Swapping: " << currCourse.courseID << " and " << courses[subIndex].courseID << " Index: " << index << " subIndex: " << subIndex <<  endl;
                    swapCourse = courses[subIndex];
                    courses[subIndex] = currCourse;
                    courses[index] = swapCourse;
                    break;
                }
                subIndex++;
            }
            if (subIndex == courses.size()) {
                index++;
                subIndex = index + 1;
            }else {
                subIndex = index + 1;
            }
        }
    }else if (courses.size() == 2) {//If only two values, only one swap needs to possibly happen.
        if (courses[0].courseID > courses[1].courseID) {
            Course currCourse = courses[0];
            Course swapCourse = courses[1];
            courses[0] = swapCourse;
            courses[1] = currCourse;
        }
    }
}

void sortPreReqs(vector<string> &preReqs) {//Same algorithm as the above function, rather it is used to sort a vector of strings in the same manner.
    int index = 0;
    int subIndex = 1;
    if (preReqs.size() > 2) {//If more than two prereqs, a more complicated loop system is used.
        while (index < preReqs.size() - 1) {//While index is less than size of vector minus 1
            string currID = preReqs[index];
            while (subIndex < preReqs.size()) {//While subIndex is less that size of vector
                if (currID > preReqs[subIndex]) {//If the preReq ID is less than another in the vector
                    string swapID = preReqs[subIndex];//Swap values
                    preReqs[subIndex] = currID;
                    preReqs[index] = swapID;
                    break;
                }
                subIndex++;
            }
            if (subIndex == preReqs.size()) {//Increments both if end of internal loop is reached without a swap meaning current index has lowest value from index to end.
                index++;
                subIndex = index + 1;
            }else {//Increment only subIndex to compare against rest of values.
                subIndex = index + 1;
            }
        }
    }else if (preReqs.size() == 2) {//If only two values, only one swap needs to possibly happen.
        if (preReqs[0] > preReqs[1]) {
            string currID = preReqs[0];
            string swapID = preReqs[1];
            preReqs[0] = swapID;
            preReqs[1] = currID;
        }
    }
}

void validatePreReqs(vector<Course> &courses) {//Used to validate all prereqs are included courses
    vector<string> preReqsNew;
    for (int i = 0; i < courses.size(); i++) {
        if (!courses[i].preReqs.empty()) {
            for (string req : courses[i].preReqs) {
                for (Course course : courses) {
                    if (req == course.courseID) {
                        preReqsNew.push_back(req);
                        break;
                    }
                }
            }
            sortPreReqs(preReqsNew);
            courses[i].preReqs = preReqsNew;
            preReqsNew.clear();
        }
    }
}

int main(int argc, const char * argv[]) {
    vector<Course> courses;
    string fileName  = getFileName();
    fstream file = openFile(fileName);
    int choice = 0;

    cout << "Welcome to the course planner!" << endl;

    while (choice != 9) {
        choice = printMenu(choice);

        switch (choice) {
            case 1:
                if (courses.empty()) {//Once data is loaded, there's no need to do it again.
                    loadFile(file, courses);
                    sortCourses(courses);
                    validatePreReqs(courses);
                }
                break;

            case 2:
                printCourses(courses);
                break;

            case 3:
                searchAndPrint(courses);
        }
    }

    closeFile(file);

    cout << "Thank you for using the course planner!" << endl;

    return 0;
}