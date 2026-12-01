

/*

Introduction to Object Oriented Programming concepts

- Evolution of Programming Languages, Object-Oriented Analysis, what is OOPS, Major Pillars of Object-Oriented Programming.
•	Class and object
•	Use of enum
•	Default constructor
•	new and delete operator
•	memory leakage
•	Destructor
•	Parameterized Constructors
•	Getter and Setter methods
•	Calling class methods
    
    Discussion on
    •	Multifile approach
    •	Use of header guards
    •	Clear explanation of stack vs heap memory



*/

// evolution of programming languages
// 1. machine learning 2. assembly language 3.procedural language 4.object oriented programming lang 5.modern programming




/*
2. Object-Oriented Analysis (OOA)
Object-Oriented Analysis means understanding a real-world problem and identifying the objects involved before writing code.
*/


/*
3. What is OOP?
Object-Oriented Programming is a programming paradigm in which we organize code using classes and objects.

A class combines:
- Data (variables / attributes)
- Behaviour (functions / methods)
*/


#include <iostream>
using namespace std;

class Student {
public:
    string name;
    int age;

    void introduce() {
        cout << "My name is " << name << endl;
        cout << "My age is " << age << endl;
    }
};

int main() {
    Student s1;

    s1.name = "Pradeep";
    s1.age = 22;

    s1.introduce();

    return 0;
}

/*
Student is a class.
s1 is an object.
name and age are data members.
introduce() is a member function.*/




/*
6. An enum (short for enumeration) is a data type that defines a fixed set of named constants. It makes code easier to read and prevents invalid values
*/
//unscoped

enum Color {
    RED,    // 0
    GREEN,  // 1
    BLUE    // 2
};

int main() {
    Color c = GREEN; // Accessed directly without "Color::"
    cout << c;       // Prints: 1
    return 0;
}

//scoped enum
enum class TrafficLight {
    RED,
    YELLOW,
    GREEN
};

// int main() {
//     TrafficLight light = TrafficLight::RED; // Must use TrafficLight::
    
//     // cout << light; // Error! Does not convert to int implicitly
//     cout << static_cast<int>(light); // Prints: 0 (must cast explicitly)
//     return 0;
// }


#include <cstdint>


enum class HttpStatus : uint16_t {
    OK = 200,
    NotFound = 404,
    ServerError = 500
};

// int main() {
//     HttpStatus status = HttpStatus::NotFound;
//     cout << static_cast<int>(status); // Prints: 404
//     return 0;
// }


/*extra

C++ mein struct kya karta hai?

struct (Structure) ka use alag-alag data types (jaise int, string, float) ko ek saath group karke ek naya data type banane ke liye hota hai.
struct Student {
    int rollNo;      // 4 bytes
    string name;     // ~24-32 bytes
    float marks;     // 4 bytes
};

int main() {
    Student s1;
    s1.rollNo = 101;
    s1.name = "Rahul";
    s1.marks = 89.5;

    cout << s1.name << " ke marks: " << s1.marks; // Output: Rahul ke marks: 89.5
    return 0;
}

*/


// 7. constructor   very very  important 

/*A constructor is a special member function in a class or struct that is automatically called when an object is created. Its main job is to initialize the object's variables.

Key Rules of a Constructor

• Same Name: It must have the exact same name as the class/struct.
• No Return Type: It has no return type (not even void).
• Automatic Call: You don't call it manually; it runs automatically when you declare an object.*/



/*

#include <iostream>
#include <string>
#include <utility> // std::move ke liye
using namespace std;

class Student {
public:
    string name;
    int* marks; // Dynamic memory taaki Copy aur Move ka farq dikhe

    // 1. Default Constructor (Bina kisi argument ke)
    Student() {
        name = "Unknown";
        marks = new int(0);
        cout << "1. Default Constructor called" << endl;
    }

    // 2. Parameterized Constructor (Custom values ke saath)
    Student(string n, int m) {
        name = n;
        marks = new int(m);
        cout << "2. Parameterized Constructor called" << endl;
    }

    // 3. Copy Constructor (Doosre object ki copy banata hai)
    Student(const Student& obj) {
        name = obj.name;
        marks = new int(*obj.marks); // Nayi memory mein value copy ki
        cout << "3. Copy Constructor called" << endl;
    }

    // 4. Move Constructor (Resource transfer karta hai bina copy kiye)
    Student(Student&& obj) noexcept {
        name = move(obj.name);
        marks = obj.marks;    // Pointer transfer kar liya
        obj.marks = nullptr;  // Purane object ko khali chhod diya
        cout << "4. Move Constructor called" << endl;
    }

    // Destructor (Memory free karne ke liye)
    ~Student() {
        delete marks;
    }

    void show() {
        if (marks != nullptr)
            cout << "Name: " << name << ", Marks: " << *marks << endl;
        else
            cout << "Name: " << name << " (Moved / Empty)" << endl;
    }
};

int main() {
    Student s1;                 // 1. Default call hoga
    Student s2("Rahul", 95);    // 2. Parameterized call hoga
    Student s3 = s2;            // 3. Copy call hoga
    Student s4 = move(s2);      // 4. Move call hoga (s2 ka data s4 mein chala gaya)

    cout << "\n--- Final Values ---" << endl;
    s1.show();
    s2.show(); // Ab s2 khali ho chuka hai
    s3.show();
    s4.show();

    return 0;
}


move constructor
-> basically copying but only pointer, and remove jisse copy huwa

A Move Constructor is a special constructor in C++ (ClassName(ClassName&&)) that transfers memory/resource ownership from a temporary object to a new object without copying, making programs much faster.

2. When Does the Compiler Create It by Default?
• No custom Destructor (~Class())
• No custom Copy Constructor (Class(const Class&))
• No custom Copy Assignment Operator (operator=(const Class&))
• No custom Move Assignment Operator (operator=(Class&&))


// destructor
A destructor (~ClassName()) is automatically invoked right before an object is destroyed and its memory is freed.

When a Destructor is Invoked:

• End of Scope (Local Objects): When a function, loop, or { } block finishes executing for a stack-allocated object.
• delete Keyword (Dynamic Objects): When you manually call delete ptr; on an object created with new.
• Program Termination (Global / Static Objects): When main() finishes and the program exits.
• Temporary Objects: Immediately after the single line/expression where a temporary object (like Box()) was created finishes.
• Container / Parent Destruction: When a std::vector is cleared/destroyed, or when an outer object containing another object as a member is destroyed.
• Stack Unwinding (Exceptions): When an exception is thrown and the program exits the current scope to find a catch block.
(Note: Destructors are always called in the reverse order of object creation—Last In, First Out).


and // when does desctructor call in reference variable okay

#include <iostream>
using namespace std;

class Box {
public:
    string name;
    Box(string n) : name(n) {
        cout << "Constructor: " << name << endl;
    }
    ~Box() {
        cout << "Destructor:  " << name << endl;
    }
};

int main() {
    // --- CASE 1: Reference scope se bahar jaye (Destructor CALL NAHI HOGA) ---
    Box b1("Stack_Box");
    {
        Box& ref1 = b1; // Sirf ek nickname bana
        cout << "Inner block khatam ho raha hai..." << endl;
    } // Yahan ref1 khatam hua, lekin b1 zinda hai -> Destructor CALL NAHI HOGA!
    cout << "Abhi bhi main() ke andar hain.\n" << endl;


    // --- CASE 2: Dynamic object ke reference ko 'delete &ref' karna (Destructor CALL HOGA) ---
    Box* ptr = new Box("Heap_Box");
    Box& ref2 = *ptr; // Dynamic object ka reference

    // delete ref2;  // <-- ERROR! Reference ko directly delete nahi kar sakte
    delete &ref2;    // <-- VALID! Address (&ref2) pass kiya -> Destructor CALL HOGA!
    cout << "Heap_Box delete ho chuka hai.\n" << endl;


    // --- CASE 3: Stack object ke reference ko 'delete &ref' karna (KABHI NA KAREIN) ---
    // delete &b1;   // <-- CRASH! Stack memory ko delete nahi kar sakte


    cout << "Main khatam ho raha hai..." << endl;
    return 0; 
} // Yahan asli object 'b1' (Stack_Box) ka scope khatam hua -> Ab iska Destructor CALL HOGA!



*/


//8. getter and setter method, 
// used to read and write private variable

//9.calling class method, 
// we can call class method using . operator
// and -> this is used when pointers things accesssing
// means if dynamically we created object then use ->
// and in rererence variable use .


//10. new and delete operator 
// use to allocate heap memory and delete it from heap
/*
int* ptr = new int;

*ptr = 100;
cout << *ptr;
delete ptr;

int* arr = new int[5];
delete[] arr;
arr = nullptr;

*/


//11. memory leakage 
// if you dynamically creted objects and you forget to delete it then it is called memory leak
// weather you assign nullptr or not delete you have to call 

//12  destructor -> we done it above
// in constructor -> it is call
//but understand some rules
/*

Here are the core rules for a C++ Destructor (short & crisp):
• Name: Same as the class name preceded by a tilde ~ (e.g., ~Student()).
• No Return Type or Arguments: Takes no parameters and has no return type (not even void).
• Only One: Cannot be overloaded—a class can have only one destructor.
• Public: Must be placed in the public: section.
• Automatic & Reverse Order: Invoked automatically at the end of scope or upon delete, running in LIFO (reverse) order of creation.
• No Exceptions: Implicitly noexcept—never throw exceptions from a destructor.
• Virtual in Inheritance: Always declare virtual ~Base() in a base class when using inheritance/polymorphism.

// destructor can be virtual but constructor not
*/


/*
13. Multifile Approach
In real-world software development, we don't generally write the entire application in one file.

Instead, we divide code into multiple files.

main.cpp   , student.cpp and student.h

Why use multiple files?
1. Code becomes organized.
2. Easy to maintain.
3. Multiple developers can work on different files.
4. Reusability improves.
5. Large projects become easier to manage.

*/


/*
14 Header guards prevent a header file from being included multiple times in the same .cpp file,

Understanding each line:
- #ifndef STUDENT_H: Checks whether STUDENT_H is not defined.
- #define STUDENT_H: Defines the macro.
- #endif: Ends the conditional block.

*/


/*
15. Stack vs Heap Memory
This is one of the most important topics in C++.

Memory used by a running program is organized into different regions. Two important regions to understand are the stack and heap.
*/