#include <string>
#include <limits>
#include <iostream>
#include <stdlib.h>
#include <stdbool.h>

struct Student {
    std::string name;
    int roll_number;
    float marks;
    struct Student *next;
    Student (std::string name, int roll_number, float marks) {
        this -> name = name;
        this -> roll_number = roll_number;
        this -> marks = marks;
        this -> next = nullptr;
    }
};


struct Student * display_student_information (struct Student *head) {
    struct Student *temp = head;
    int count = 1;
    
    if (head == nullptr) {
        std::cout << "\nStudent list is empty. Nothing to display !" << std::endl;
    } else {
        std::cout << std::endl;
        std::cout << "No.\tName\t\tRoll number\t\tMarks" << std::endl;
        while (temp != nullptr) {
            std::cout << count << "\t" << temp -> name << "\t\t"
            << temp -> roll_number << "\t\t\t" << temp -> marks << std::endl;
            count += 1;
            if (temp -> next == nullptr)
                std::cout << "\n\t\t--END of list--" << std::endl;
            temp = temp -> next;
        }
        std::cout << std::endl;
    }
    return head;
}

struct Student * student_entry (std::string init_name, int init_roll_number, float init_marks) {
    struct Student *student_node = new Student (init_name, init_roll_number, init_marks);
    
    if (student_node == nullptr) {
        std::cout << "Memory allocation failed !" << std::endl;
        return nullptr;
    } else {
        student_node -> name = init_name;
        student_node -> roll_number = init_roll_number;
        student_node -> marks = init_marks;
        student_node -> next = nullptr;
    }
    return student_node;
}

struct Student *head = nullptr;

struct Student * add_student (std::string name, int roll_number, float marks) {
    struct Student *temp = head,
                   *student = student_entry (name, roll_number, marks);
    
    std::cout << std::endl;
    if (head == nullptr) {
        head = student;
        std::cout << "List was empty. New student list created." << std::endl;
        std::cout << "\nStudent added to the list successfully !" << std::endl;
    } else {
        while (temp -> next != nullptr) {
            temp = temp -> next;
        }
        temp -> next = student;
        temp = student;
        std::cout << "\nStudent added successfully!\n" << std::endl;
    }
    return student;
    std::cout << std::endl;
}

struct Student * insert_student_at_other (int position, std::string name, int roll_number, float marks) {
    struct Student *temp = head,
                   *new_student = student_entry (name, roll_number, marks);
    
    std::cout << std::endl;
    if (position <= 1 || head == nullptr) {
        new_student -> next = head;
        head = new_student;
        std::cout << "Student added at " << position << " position !" << std::endl;
    } else {
        for (int i = 1; i < position - 1 && temp -> next != nullptr; i += 1) {
            temp = temp -> next;
        }
        new_student -> next = temp -> next;
        temp -> next = new_student;
        temp = new_student;
        std::cout << "Student added at " << position << " position !" << std::endl;
    }
    return head;
    std::cout << std::endl;
}

struct Student * delete_student (int roll_number) {
    struct Student *temp = head,
                   *previous = nullptr;
    
    std::cout << std::endl;
    if (head == nullptr)
        std::cout << "List is already empty. Nothing to delete !" << std::endl;
    
    if (head -> roll_number == roll_number) {
        head = temp -> next;
        std::cout << "\nStudent with roll number '" << roll_number << "' deleted !" << std::endl;
        delete temp;
        return head;
    }
    
    while (temp != nullptr && temp -> roll_number != roll_number) {
        previous = temp;
        temp = temp -> next;
    }
    if (temp == nullptr) {
        std::cout << "\nRecord with roll number " << roll_number << " not found !" << std::endl;
    } else if (temp -> roll_number == roll_number) {
        previous -> next = temp -> next;
        std::cout << "\nStudent with roll number '" << roll_number << "' deleted !" << std::endl;
        delete temp;
    }
    return head;
    std::cout << std::endl;
}

struct Student * update_student_information (int position) {
    struct Student *temp = head;
    
    for (int i = 1; i < position; i += 1) {
        temp  = temp -> next;
    }
    std::string new_name;
    int new_roll_number;
    float new_marks;
    
    std::cout << std::endl;
    std::cout << "What information do you want to update ?" << std::endl;
    std::cout << "\n1. Name\n2. Roll Number\n3. Marks \nEnter your choice: ";
    int choice; std::cin >> choice;
    
    if (choice == 1) {
        std::cout << "Enter new name: ";
        std::cin >> new_name;
        temp -> name = new_name;
    } else if (choice == 2) {
        std::cout << "Enter new roll number: ";
        std::cin >> new_roll_number;
        temp -> roll_number = new_roll_number;
    } else if (choice == 3) {
        std::cout << "Enter new marks: ";
        std::cin >> new_marks;
        temp -> marks = new_marks;
    } else {
        std::cout << "Enter new name: ";
        std::cin >> new_name;
        temp -> name = new_name;
        
        std::cout << "Enter new roll number: ";
        std::cin >> new_roll_number;
        temp -> roll_number = new_roll_number;
        
        std::cout << "Enter new marks: ";
        std::cin >> new_marks;
        temp -> marks = new_marks;
    }
    std::cout << std::endl;
    return display_student_information (head);
}

struct Student * search_student (int roll_number_search) {
    struct Student *temp = head;
    bool found = false;
    
    std::cout << std::endl;
    while (temp != nullptr) {
        if (temp -> roll_number == roll_number_search) {
            std::cout << "\nStudent record found !" << std::endl;
            std::cout << "Name: " << temp -> name << std::endl;
            std::cout << "Roll number: " << temp -> roll_number << std::endl;
            std::cout << "Marks: " << temp -> marks << std::endl;
            found = true;
            break;
        }
        temp = temp -> next;
    }
    if (found == false)
        std::cout << "Student with roll number '" << roll_number_search << "' not found!" << std::endl;
    return head;
    std::cout << std::endl;
}

void total_student_count () {
    struct Student *temp = head;
    int count = 0;
    
    std::cout << std::endl;
    while (temp != nullptr) {
        temp = temp -> next;
        count += 1;
    }
    if (count <= 1)
        std::cout << "Total student count: " << count << std::endl;
    if (count > 1)
        std::cout << "Total students count: " << count << std::endl;
    std::cout << std::endl;
}

int main (void) {
    while (true) {
        std::cout << std::endl;
        std::cout << "-----STUDENT RECORD MANAGEMENT SYSTEM-----" << std::endl;
        std::cout << std::endl;
        std::cout << "1. Display student list"
                  << "\n2. Add student"
                  << "\n3. Insert student at other position"
                  << "\n4. Update  student information"
                  << "\n5. Delete student record"
                  << "\n6. Search student record"
                  << "\n7. Count total students"
                  << "\n8. Exit"
                  << std::endl;
        std::cout << "\nEnter your choice: ";
        std::string choice; std::cin >> choice;
        
        if (choice == "display" || choice == "Display" || choice == "1") {
            display_student_information (head);
        }
        
        else if (choice == "add" || choice == "Add" || choice == "2") {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Enter the student name: ";
            std::string name; std::getline (std::cin, name);
            
            std::cout << "Enter students's roll number: ";
            int roll_number; std::cin >> roll_number;
            
            std::cout << "Enter student's marks: ";
            float marks; std::cin >> marks;
            
            add_student (name, roll_number, marks);
        }
        
        else if (choice == "insert" || choice == "Insert" || choice == "3") {
            std::cout << "Enter the position you want to insert in: ";
            int position; std::cin >> position;
            
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Enter the student name: ";
            std::string name; std::getline (std::cin, name);
            
            std::cout << "Enter students's roll number: ";
            int roll_number; std::cin >> roll_number;
            
            std::cout << "Enter student's marks: ";
            float marks; std::cin >> marks;
            
            insert_student_at_other (position, name, roll_number, marks);
        }
        
        else if (choice == "update" || choice == "Update" || choice == "4") {
            std::cout << "Enter the student's position number to update: ";
            int position; std::cin >> position;
            
            update_student_information (position);
        }
        
        else if (choice == "delete" || choice == "Delete" || choice == "5") {
            std::cout << "Enter the roll number of the student to delete record: ";
            int roll_number; std::cin >> roll_number;
            
            delete_student (roll_number);
        }
        
        else if (choice == "search" || choice == "Search" || choice == "6") {
            
            std::cout << "Enter the student's roll number to search: ";
            int roll_number; std::cin >> roll_number;
            
            search_student (roll_number);
        }
        
        else if (choice == "count" || choice == "Count" || choice == "7") {
            total_student_count ();
        }
        
        else if (choice == "exit" || choice == "Exit" || choice == "8")
            exit (0);
        else
            std::cout << "Enter a valid option !" << std::endl;
    }
}
