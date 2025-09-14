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
};

class Group
{
    char* name;
    Student** students;
    int countOfStudents;
    Subject* subject;
    int countOfSubj;
    int** grades;

public:
    Group(const char* n, int countSt, int sbCount)
    {
        name = new char[strlen(n) + 1];
        strcpy_s(name, strlen(n) + 1, n);
        countOfStudents = countSt;
        countOfSubj = sbCount;
        grades = new int* [countOfStudents];
        for (int i = 0; i < countOfStudents; ++i)
        {
            for (int j = 0; j < countOfSubj; ++j)
            {
                grades[countOfStudents][countOfSubj] = 0;
            }
        }
    }
    ~Group()
    {
        delete[]name;
        delete[]students;
        delete[]subject;
    }
   
};
int main()
{
    std::cout << "Hello World!\n";
}
