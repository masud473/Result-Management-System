#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <unordered_map>
#include <map>
#include <cmath>
using namespace std;
template <typename T>
void cinput(T &s, const string &prompt = "")
{
    while (true)
    {
        if (prompt.size())
            cout << prompt;
        if (cin >> s)
        {
            break;
        }
        else
        {
            cout << "Invalid Input\n";
            cin.clear();
            cin.ignore();
        }
    }
}
int convert(string &s)
{
    int val = 0;
    for (auto i : s)
    {
        if ('0' <= i && i <= '9')
        {
            val = val * 10 + (i - '0');
        }
        else
            return -1;
    }
    return val;
}
void printGradeInfoFromGPA(float gpa)
{
    if (gpa > 4.0f || gpa < 0.0f)
    {
        cout << "Invalid GPA! Value must be between 0.00 and 4.00." << endl;
    }
    else if (gpa == 4.00f) // 4.00 (A+)
    {
        cout << "Grade: A+" << endl;
        cout << "Class: First Class" << endl;
    }
    else if (gpa >= 3.75f) // 3.75 to 3.99 (A)
    {
        cout << "Grade: A" << endl;
        cout << "Class: First Class" << endl;
    }
    else if (gpa >= 3.50f) // 3.50 to 3.74 (A-)
    {
        cout << "Grade: A-" << endl;
        cout << "Class: First Class" << endl;
    }
    else if (gpa >= 3.25f) // 3.25 to 3.49 (B+)
    {
        cout << "Grade: B+" << endl;
        cout << "Class: First Class" << endl;
    }
    else if (gpa >= 3.00f) // 3.00 to 3.24 (B)
    {
        cout << "Grade: B" << endl;
        cout << "Class: First Class" << endl;
    }
    else if (gpa >= 2.75f) // 2.75 to 2.99 (B-)
    {
        cout << "Grade: B-" << endl;
        cout << "Class: Second Class" << endl;
    }
    else if (gpa >= 2.50f) // 2.50 to 2.74 (C+)
    {
        cout << "Grade: C+" << endl;
        cout << "Class: Second Class" << endl;
    }
    else if (gpa >= 2.25f) // 2.25 to 2.49 (C)
    {
        cout << "Grade: C" << endl;
        cout << "Class: Second Class Upper" << endl;
    }
    else if (gpa >= 2.00f) // 2.00 to 2.24 (D)
    {
        cout << "Grade: D" << endl;
        cout << "Class: Third Class" << endl;
    }
    else // 0.00 to 1.99 (F)
    {
        cout << "Grade: F" << endl;
        cout << "Class: Fail" << endl;
    }
}

class Subject
{
public:
    string name;
    string code;
    int partA = 0, partB = 0;
    int avgct = 0;
    int extra = 0;
    int total = 0;
    float grade = 0;
    Subject() {};
    Subject(string &x, string &y)
    {
        name = x;
        code = y;
    }
    void inputmarks()
    {
        inputct();
        cinput(extra, "Enter extra: ");
        cinput(partA, "Enter partA: ");
        cinput(partB, "Enter PartB: ");
        calc();
        cout << '\n';
    }
    void calc()
    {
        total = partA + partB + extra + avgct;
        grade = calculateGPA(total);
    }
    void inputct()
    {
        string temp;
        int val;
        priority_queue<int> ct;
        cout << "Enter ct mark (or 'done' to finish): ";
        while (temp != "done")
        {
            cin >> temp;
            if (temp == "done")
            {
                break;
            }
            val = convert(temp);
            if (val != -1)
            {
                ct.push(val);
            }
            else
            {
                cout << "Wrong Info! Try Again\n";
            }
        }
        int i = 0;
        float sum = 0;
        while (i < 3 && ct.size())
        {
            sum += ct.top();
            ct.pop();
            i++;
        }
        sum /= 3.00;
        avgct = ceil(sum);
    }
    void update()
    {
        cout << "What do you want to update?\n"
             << "1. update partA\n"
             << "2. update partB\n"
             << "3. update extra\n"
             << "4. Input all ct marks\n"
             << "Enter your option: ";
        int option;
        cinput(option, "Enter option: ");

        if (option == 1)
        {
            cinput(partA, "Enter partA: ");
        }
        else if (option == 2)
        {
            cinput(partB, "Enter PartB: ");
        }
        else if (option == 3)
        {
            cinput(extra, "Enter extra: ");
        }
        else if (option == 4)
        {
            inputct();
        }
        calc();
    }
    // Function 1: Calculates and returns GPA based on marks
    float calculateGPA(int marks)
    {
        if (marks >= 80 && marks <= 100)
            return 4.00;
        else if (marks >= 75 && marks <= 79)
            return 3.75;
        else if (marks >= 70 && marks <= 74)
            return 3.50;
        else if (marks >= 65 && marks <= 69)
            return 3.25;
        else if (marks >= 60 && marks <= 64)
            return 3.00;
        else if (marks >= 55 && marks <= 59)
            return 2.75;
        else if (marks >= 50 && marks <= 54)
            return 2.50;
        else if (marks >= 45 && marks <= 49)
            return 2.25;
        else if (marks >= 40 && marks <= 44)
            return 2.00;
        else if (marks >= 0 && marks <= 39)
            return 0.00;
        else
            return -1.0; // Indicates invalid input
    }

    // Function 2: Prints grade information based on GPA

    void print()
    {
        cout << "Results for " << name << "-" << code << ":\n";
        cout << "Part A: " << partA << endl;
        cout << "Part B: " << partB << endl;
        cout << "Others: " << extra + avgct << endl;
        cout << "total: " << total << endl;
        // The grade variable already holds the calculated GPA
        cout << "GPA: " << grade << endl;
        printGradeInfoFromGPA(grade); // Call the new function with the calculated GPA
        cout << endl;
    }
};

class Student
{
public:
    string name;
    string roll;
    map<int, map<string, Subject>> sem;

    void update()
    {
        int num = 0;

        while (num < 1 || num > 8)
        {
            cout << "Semister Number: ";
            cin >> num;
        }
        cout << "Course name: ";
        string coursename, coursecode;
        cin.ignore();
        getline(cin, coursename, '\n');
        cout << "Course code: ";
        getline(cin, coursecode, '\n');

        if (sem.count(num) && sem[num].count(coursecode))
        {
            Subject i = sem[num][coursecode];
            cout << "Course marks registered\n"
                 << "1. Update marks\t 2. Delete full entry";
            int option;
            cin >> option;
            if (option == 1)
            {
                i.update();
                return;
            }
            else if (option == 2)
            {
                sem[num].erase(coursecode);
                cout << "Deletion Complete\n";
                return;
            }
        }

        Subject temp(coursename, coursecode);
        temp.inputmarks();
        sem[num][coursecode] = temp;
        cout << "New course result added" << '\n';
    }

    void print()
    {
        cout << "Giving results of " << name << " " << roll << "\n";
        for (auto &i : sem)
        {

            float gpa = 0.00f;
            int n = i.second.size();
            if (n)
            {
                cout << "Semister->" << i.first << "\n";
                for (auto &j : i.second)
                {
                    j.second.print();
                    gpa += j.second.grade > 0 ? j.second.grade : 0;
                }
                gpa /= n;
                cout << "\nSemister Total:\n";
                printGradeInfoFromGPA(gpa);
            }
        }
        cout << '\n';
    }
};

void display(Student &s)
{
    while (true)
    {

        int option;

        cout << "Student Name: "
             << s.name
             << " roll: "
             << s.roll
             << '\n'
             << "press-\n"
             << "1. Update info\t"
             << "2. Check Stats\t"
             << "3. End\n";
        cin >> option;
        if (option == 3)
        {
            break;
        }
        else if (option == 2)
        {
            s.print();
        }
        else if (option == 1)
        {
            s.update();
        }

        else
        {
            cout << "Invalid Input\n";
        }
    }
}

int main(int argc, char const *argv[])
{
    unordered_map<string, Student> m;
    string input;

    while (true)
    {
        cout << "Input Id of student or quit for end\n";
        cin >> input;
        if (input == "quit")
        {
            return 0;
        }

        if (m.find(input) != m.end())
        {

            display(m[input]);
        }
        else
        {
            cout << "Student not found\n"
                 << "Do you want to add student?\n"
                 << "1.yes\t2.no\n";
            int ques;
            cinput(ques);
            while (true)
            {
                if (ques == 1)
                {
                    Student it;
                    cout << "Student name: ";
                    cin.ignore();
                    getline(cin, it.name, '\n');
                    it.roll = input;
                    m[input] = it;
                    display(m[input]);
                    break;
                }
                else if (ques == 2)
                {
                    break;
                }
                else
                    cout << "Wrong input\n";
            }
        }
    }
    return 0;
}
