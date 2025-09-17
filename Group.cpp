#include <iostream>
using namespace std;

class Subject
{
    char* name;
public:
    Subject(const char* n)
    {
        name = new char[strlen(n) + 1];
        strcpy_s(name, strlen(n) + 1, n);
	}
    Subject(const Subject& obj)
    {
        name = new char[strlen(obj.name) + 1];
        strcpy_s(name, strlen(obj.name) + 1, obj.name);
    }

    const char * getName()
    {
        return name;
    }
    ~Subject()
    {
        delete[]name;
	}
};

class Student
{
    char* name;
    int* mark;
    int size;
public:
    Student(const char* n, int s)
    {
        name = new char[strlen(n) + 1];
        strcpy_s(name, strlen(n) + 1, n);
        size = s;
        mark = new int[s];
        for (int i = 0; i < size; ++i)
        {
            mark[i] = 0;
        }
	}
    Student(const Student& obj)
    {
        name = new char[strlen(obj.name) + 1];
        strcpy_s(name, strlen(obj.name) + 1, obj.name);

        size = obj.size;
        mark = new int[size];
        for (int i = 0; i < size; ++i)
        {
            mark[i] = obj.mark[i];
        }
    }

    void listMarks()
    {
        for (int i = 0; i < size; ++i)
        {
            cout << mark[i] << " ";
        }
        cout << endl;
    }
    ~Student()
    {
        delete[]name;
        delete[]mark;
	}
    int getMark(int index)
    {
        return mark[index];
    }
    const char * getName()
    {
        return name;
	}
    void setMark(int index, int mark)
    {
        this->mark[index] = mark;
    }
};

class Group
{
    char* name;
    Student** students;
    int countOfStudents;
    Subject** subject;
    int countOfSubj;
    int currentStudents;
    int currentSubjects;
public:
    Group(const char* n, int countSt, int sbCount)
    {
        name = new char[strlen(n) + 1];
        strcpy_s(name, strlen(n) + 1, n);
        countOfStudents = countSt;
        countOfSubj = sbCount;
        students = new Student * [countOfStudents];
        subject = new Subject * [countOfSubj];
        currentStudents = 0;
        currentSubjects = 0;
    }
    Group(const Group& obj)
    {
        name = new char[strlen(obj.name) + 1];
        strcpy_s(name, strlen(obj.name) + 1, obj.name);
        countOfStudents = obj.countOfStudents;
        countOfSubj = obj.countOfSubj;
        currentStudents = obj.currentStudents;
        currentSubjects = obj.currentSubjects;
        students = new Student * [countOfStudents];
        for (int i = 0; i < currentStudents; ++i)
        {
            students[i] = new Student(*obj.students[i]);
        }
        subject = new Subject * [countOfSubj];
        for (int i = 0; i < currentSubjects; ++i)
        {
            subject[i] = new Subject(*obj.subject[i]);
        }
    }

    ~Group()
    {
        delete[]name;
        for (int i = 0; i < currentStudents; ++i)
        {
            delete students[i];
        }
        delete[] students;
        for (int i = 0; i < currentSubjects; ++i)
        {
            delete subject[i];
        }
        delete[] subject;
    }
    void listStudents()
    {
        for (int i = 0; i < currentStudents; ++i)
        {
            cout << students[i]->getName() << endl;
        }
    }
    void listSubj()
    {
        for (int i = 0; i < currentSubjects; ++i)
        {
            cout << subject[i]->getName() << endl;
        }
    }
    void printAllMarks()
    {
        cout << "Name\t";
        for (int i = 0; i < countOfSubj; ++i)
        {
            cout << subject[i]->getName() << "\t";
        }
        cout << endl;
        for (int i = 0; i < countOfStudents; ++i)
        {
            cout << students[i]->getName() << "\t";
            for (int j = 0; j < countOfSubj; ++j)
            {
                cout << students[i]->getMark(j) << "\t";
            }
            cout << endl;
        }
    }
    void addNewStudent()
    {
        char name[100];
        cout << "Enter the name of student: " << endl;
        cin.getline(name, 100);
        Student* newStudent = new Student(name, countOfSubj);
        students[currentStudents] = newStudent;
        currentStudents++;
    }
    void addNewSubject()
    {
        char name[100];
        cout << "Enter the name of subject: " << endl;
        cin.getline(name, 100);
        Subject* newSubject = new Subject(name);
        subject[currentSubjects] = newSubject;
        currentSubjects++;
    }
    void setAllMarks()
    {
        for (int i = 0; i < countOfStudents; ++i)
        {
            cout << "Enter marks for student" << i + 1 << ": " << endl;

            for (int j = 0; j < countOfSubj; ++j)
            {
                int mark;
                cout << "Enter marks for subject" <<j + 1 << ": " << endl;
                cin >> mark;
                students[i]->setMark(j, mark);
            }
        }
    }
    void AverageGrades()
    {
        for (int i = 0; i < countOfStudents; ++i)
        {
            double sum = 0.0;
            for (int j = 0; j < countOfSubj; ++j)
            {
                sum += students[i]->getMark(j);
            }
            double StudentAverage = sum / countOfSubj;
            cout << students[i]->getName() << " average grade is " << StudentAverage << endl;
        }
    }
    void averageGradesInSubjects()
    {
        for (int i = 0; i < countOfSubj; ++i)
        {
            double sum = 0.0;
            for (int j = 0; j < countOfStudents; ++j)
            {
                sum += students[j]->getMark(i);
            }    
            double SubjectAverage = sum / countOfStudents;
            cout << subject[i]->getName() << " average grade is " << SubjectAverage << endl;
        }
        
    }
    void AverageGradesGroup()
    {
        double sum = 0.0;
        for (int i = 0; i < countOfStudents; ++i)
        {
            for (int j = 0; j < countOfSubj; ++j)
            {
                sum += students[i]->getMark(j);
            }
        }
        double GroupAverage = sum / (countOfStudents * countOfSubj);
        cout << "Group average grade is " << GroupAverage << endl;
    }
    void minMaxGrades()
    {
        for (int i = 0; i < countOfSubj; ++i)
        {
            int maxMark = 0;
            const char* StudentNameMax = nullptr;
            const char* StudentNameMin = nullptr;
            int minMark = 12;
            for (int j = 0; j < countOfStudents; ++j)
            {
                if (students[j]->getMark(i) > maxMark)
                {
					maxMark = students[j]->getMark(i);
                    StudentNameMax = students[j]->getName();
                }
                if (minMark > students[j]->getMark(i))
                {
                    minMark = students[j]->getMark(i);
                    StudentNameMin = students[j]->getName();
                }
            }
            cout << "Max mark for " << subject[i]->getName() << " is " << maxMark << " of student " << StudentNameMax << endl;
            cout << "Min mark for " << subject[i]->getName() << " is " << minMark << " of student " << StudentNameMin << endl;
        }
    }
};
int main()
{
    int countStudents;
    int countSubjects;
    char GroupName[20];
    cout << "Enter the number of students: ";
    cin >> countStudents;
    cout << "Enter the number of subjects: ";
    cin >> countSubjects;
    cout << "Enter the name of the group: ";
    cin.ignore();
    cin.getline(GroupName, 100);
    Group obj1(GroupName, countStudents, countSubjects);
    for (int j = 0; j < countSubjects; ++j)
    {
        obj1.addNewSubject();
    }
    for (int i = 0; i < countStudents; ++i)
    {
        obj1.addNewStudent();  
    }
    obj1.setAllMarks();
    obj1.printAllMarks();
    obj1.AverageGrades();
    obj1.averageGradesInSubjects();
    obj1.AverageGradesGroup();
	obj1.minMaxGrades();
}
