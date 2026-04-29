#include <iostream>
#include <string>
using namespace std;
// Model
class Employee {
private:
    int id;
    string name, email;
public:
    Employee() : id(0), name(""), email("") {}
    Employee(int id, string name, string email) {
        this->id = id;
        this->name = name;
        this->email = email;
    }

    void setName(string name) { this->name = name; }
    void setEmail(string email) { this->email = email; }
    void setId(int id) { this->id = id; }

    string getName()  const { return name; }
    string getEmail() const { return email; }
    int    getId()    const { return id; }
};

// View
class EmployeeView {
public:
    void printEmployeeDetails(const Employee& employee) {
        cout << "\n--- Employee Details ---\n";
        cout << "ID    : " << employee.getId() << endl;
        cout << "Name  : " << employee.getName() << endl;
        cout << "Email : " << employee.getEmail() << endl;
        cout << "------------------------\n";
    }
};

//  Controller
class EmployeeController {
private:
    Employee* e;
    EmployeeView* ev;

public:
    EmployeeController(Employee* e, EmployeeView* ev) : e(e), ev(ev) {}

    void setEmployeeName(string name) { e->setName(name); }
    void setEmployeeEmail(string email) { e->setEmail(email); }
    void setEmployeeId(int id) { e->setId(id); }
    string getEmployeeName() { return e->getName(); }
    string getEmployeeEmail() { return e->getEmail(); }
    int getEmployeeId() { return e->getId(); }

    bool hasEmployeeData() {
        return e->getId() != 0;
    }

    void view() {
        ev->printEmployeeDetails(*e);
    }
};
int main() {
    Employee employee;
    EmployeeView view;
    EmployeeController controller(&employee, &view);

    int choice;

    do {
        cout << "\n1- Enter Data\n";
        cout << "2- Update Name\n";
        cout << "3- Update Email\n";
        cout << "4- Update ID\n";
        cout << "5- Show Data\n";
        cout << "0- Exit\n";
        cout << "Choose: ";

        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            int id;
            string name, email;

            cout << "Enter id: ";
            cin >> id;
            cin.ignore();

            if (id <= 0) {
                cout << "wrong id\n";
                continue;
            }

            cout << "Enter name: ";
            getline(cin, name);

            if (name == "") {
                cout << "name empty\n";
                continue;
            }

            cout << "Enter email: ";
            getline(cin, email);

            if (email == "") {
                cout << "email empty\n";
                continue;
            }
            controller.setEmployeeId(id);
            controller.setEmployeeName(name);
            controller.setEmployeeEmail(email);

            cout << "done\n";
        }

        else if (choice == 2) {
            if (!controller.hasEmployeeData()) {
                cout << "no data\n";
                continue;
            }
            cout << "old name: " << controller.getEmployeeName() << endl;
            string name;
            cout << "new name: ";
            getline(cin, name);
            if (name == "") {
                cout << "empty\n";
                continue;
            }
            controller.setEmployeeName(name);
            cout << "updated\n";
        }
        else if (choice == 3) {
            if (!controller.hasEmployeeData()) {
                cout << "no data\n";
                continue;
            }
            cout << "old email: " << controller.getEmployeeEmail() << endl;
            string email;
            cout << "new email: ";
            getline(cin, email);
            if (email == "") {
                cout << "empty\n";
                continue;
            }
            controller.setEmployeeEmail(email);
            cout << "updated\n";
        }
        else if (choice == 4) {
            if (!controller.hasEmployeeData()) {
                cout << "no data\n";
                continue;
            }
            cout << "old id: " << controller.getEmployeeId() << endl;
            int id;
            cout << "new id: ";
            cin >> id;
            cin.ignore();
            if (id <= 0) {
                cout << "wrong id\n";
                continue;
            }
            controller.setEmployeeId(id);
            cout << "updated\n";
        }
        else if (choice == 5) {
            if (!controller.hasEmployeeData()) {
                cout << "no data\n";
                continue;
            }
            controller.view();
        }
        else if (choice == 0) {
            cout << "bye\n";
        }
        else {
            cout << "wrong choice\n";
        }
    } while (choice != 0);
    return 0;
}