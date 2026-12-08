#include <iostream>
#include <iomanip>
#include <string>
#include <limits>

using namespace std;

enum Speciality
{
    KN,  // Комп'ютерні науки
    INF, // Інформатика
    ME,  // Математика та економіка
    FI,  // Фізика та інформатика
    TN   // Трудове навчання
};
union ThirdGrade
{
    int programming;       // Оцінка з програмування
    int numericalMethods;  // Оцінка з чисельних методів
    int pedagogy;          // Оцінка з педагогіки
};

struct Student
{
    string surname;       
    int course;           
    Speciality speciality;
    int physics;          
    int mathematics;      
    ThirdGrade thirdGrade;
};

const string specialityNames[] =
{
    "Computer Science",
    "Informatics",
    "Mathematics and Economics",
    "Physics and Informatics",
    "Technology Education"
};

string GetSpecialityName(Speciality speciality)
{
    switch (speciality)
    {
    case KN:  return "Computer Science";
    case INF: return "Informatics";
    case ME:  return "Math and Economics";
    case FI:  return "Physics and Informatics";
    case TN:  return "Technology Education";
    default:  return "Unknown";
    }
}
int GetThirdGrade(const Student& student);
void Create(Student* students, int n);
void Print(const Student* students, int n);
void ExcellentStudents(const Student* students, int n);
double AverageAbove45(const Student* students, int n);

int main()
{
    int n;

    cout << "Enter the number of students: ";
    cin >> n;

    Student* students = new Student[n];

    Create(students, n);

    Print(students, n);

    cout << "\nExcellent students:\n";
    ExcellentStudents(students, n);

    double percent = AverageAbove45(students, n);

    cout << "\nPercentage of students with an average grade "
        << "greater than 4.5: "
        << fixed << setprecision(2)
        << percent << "%" << endl;
    delete[] students;

    return 0;
}

int GetThirdGrade(const Student& student)
{
    switch (student.speciality)
    {
    case KN:
        return student.thirdGrade.programming;

    case INF:
        return student.thirdGrade.numericalMethods;

    default:
        return student.thirdGrade.pedagogy;
    }
}
void Create(Student* students, int n)
{
    int spec;

    for (int i = 0; i < n; i++)
    {
        cout << "\nStudent #" << i + 1 << endl;

        cout << "Surname: ";
        cin >> students[i].surname;

        cout << "Course: ";
        cin >> students[i].course;

        cout << "Speciality:\n";
        cout << "0 - Computer Science\n";
        cout << "1 - Informatics\n";
        cout << "2 - Mathematics and Economics\n";
        cout << "3 - Physics and Informatics\n";
        cout << "4 - Technology Education\n";

        cout << "Your choice: ";
        cin >> spec;

        students[i].speciality = (Speciality)spec;

        cout << "Physics grade: ";
        cin >> students[i].physics;


        cout << "Mathematics grade: ";
        cin >> students[i].mathematics;

        int grade;
        cout << "Third Grade: ";
        cin >> grade;
        switch (students[i].speciality)
        {
        case KN:
            students[i].thirdGrade.programming = grade;
            break;

        case INF:
            students[i].thirdGrade.numericalMethods = grade;
            break;

        default:
            students[i].thirdGrade.pedagogy = grade;
            break;
        }

    }
}

void Print(const Student* students, int n)
{
    cout << "\n";
    cout << "=======================================================================================================================\n";
    cout << "                                                     STUDENT LIST\n";
    cout << "=======================================================================================================================\n";

    cout << left
        << setw(5) << "|No."
        << setw(15) << " |Surname"
        << setw(8) << "|Course"
        << setw(25) << "|Speciality"
        << setw(10) << "|Physics"
        << setw(12) << "|Math"
        << setw(14) << "|Programming"
        << setw(20) << "|Numerical Methods"
        << setw(11) << "|Pedagogy"
        << "-----------------------------------------------------------------------------------------------------------------------\n";

    for (int i = 0; i < n; i++)
    {
        cout << left
            << "|" << setw(5) <<  i + 1
            << "|" << setw(13) << students[i].surname
            << "|" << setw(7) << students[i].course
            << "|" << setw(24) << GetSpecialityName(students[i].speciality)
            << "|" << setw(9) << students[i].physics
            << "|" << setw(11) << students[i].mathematics;

        // Виведення третьої оцінки у відповідному стовпці
        switch (students[i].speciality)
        {
        case KN:
            cout << "|" << setw(13) << students[i].thirdGrade.programming
                << setw(20) << "|-"
                 << "|-";
            break;

        case INF:
            cout << setw(14) << "|-"
                << "|" << setw(19) << students[i].thirdGrade.numericalMethods
                 << "|-";
            break;

        default:
            cout << setw(14) << "|-"
                << setw(20) << "|-"
                << "|"  << students[i].thirdGrade.pedagogy;
            break;
        }

        cout << endl;
    }
    cout << "=======================================================================================================================\n";
}

void ExcellentStudents(const Student* students, int n)
{
    int count = 0;

    for (int i = 0; i < n; i++)
    {
        if (students[i].physics == 5 &&
            students[i].mathematics == 5 &&
            GetThirdGrade(students[i]) == 5)
        {
            cout << students[i].surname << endl;
            count++;
        }
    }

    if (count == 0)
    {
        cout << "No excellent students found.\n";
    }
}


double AverageAbove45(const Student* students, int n)
{
    int count = 0;

    for (int i = 0; i < n; i++)
    {
        double average =
            (students[i].physics +
                students[i].mathematics +
                GetThirdGrade(students[i])) / 3.0;

        if (average > 4.5)
        {
            count++;
        }
    }

    return 100.0 * count / n;
}