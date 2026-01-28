#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>
using namespace std;

class userFunction {
private:
    //Veriable.
    string name;
    int employeeID;
    char gender;
public:
    void setName(string newName) {
        name = newName;
    }
    int getEmployeeID() {
        return employeeID;
    }
    void inputdata() {
        cout << "Enter Employee Name: ";
        cin.ignore();                 
        getline(cin, name);

        cout << "Enter Employee ID: ";
        cin >> employeeID;
        cout << "Enter Employee Gender (M/F): ";
        cin >> gender;
    
    }
    //write to file function (user need to input data with inputdata function first before using this function)
    //this function will add data to a text file call employee.txt
    void writeToFile() {
        ofstream file("D:\\testing\\Employee.txt");

        if (!file) {
            cout << "Error opening file!" << endl;
            return;
        }

        file << name << endl;
        file << employeeID << endl;
        file << gender << endl;
        file.close();
        cout << "\nData saved to file successfully!\n";
    }

    void outputdata() {
        cout << "Employee Name: " <<setw(8) << "Employee ID: " << "Employee Gender: " << endl;
        cout << setw(5)<< name << setw(15) << employeeID << setw(15) << gender << endl;
    }
    //read from file function (user need to use this function to read data from employee.txt file)
    //this function will read data from employee.txt file
    void readFromFile() {
        ifstream file("D:\\testing\\Employee.txt");

        if (!file) {
            cout << "Error opening file!" << endl;
            return;
        }
        getline(file, name);
        file >> employeeID;
        file >> gender;
        file.close();
    }
};
// sort function
void sort_EmployeeID(userFunction emp[], int n) {
    userFunction temp;
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (emp[i].getEmployeeID() > emp[j].getEmployeeID()) {
                temp = emp[i];
                emp[i] = emp[j];
                emp[j] = temp;
            }
        }
    }
}

// search function
void search_EmployeeID(userFunction emp[], int n) {
    int nID;
    bool found = false;

    cout << "Enter Employee ID to search: ";
    cin >> nID;

    for (int i = 0; i < n; i++) {
        if (emp[i].getEmployeeID() == nID) {
            emp[i].outputdata();
            found = true;
            break;
        }
    }
    if (!found)
        cout << "Employee ID not found" << endl;
}

// update function
void update_EmployeeName(userFunction emp[], int n) {
    int nID;
    cout << "Enter Employee ID to update name: ";
    cin >> nID;

    for (int i = 0; i < n; i++) {
        if (emp[i].getEmployeeID() == nID) {
            string newName;
            cout << "Enter new name: ";
            cin.ignore();
            getline(cin, newName);
            emp[i].setName(newName);
            cout << "Name updated successfully." << endl;
            return;
        }
    }
    cout << "Employee ID not found" << endl;
}

// insert function
void insert_Employee(userFunction emp[], int &n, int maxSize) {
    if (n >= maxSize) {
        cout << "Employee list is full!" << endl;
        return;
    }
    cout << "Inserting new employee data." << endl;
    emp[n].inputdata();
    n++;
}

// delete function
void delete_Employee(userFunction emp[], int &n) {
    int nID;
    cout << "Enter Employee ID to delete: ";
    cin >> nID;
    for (int i = 0; i < n; i++) {
        if (emp[i].getEmployeeID() == nID) {
            for (int j = i; j < n - 1; j++) {
                emp[j] = emp[j + 1];
            }
            n--;
            cout << "Employee deleted successfully." << endl;
            cout << "\nEmployee List after deletion:\n";
    		for (int i = 0; i < n; i++) {   
        	emp[i].outputdata();
    }
            return;
        }
    }
    cout << "Employee ID not found." << endl;
}
int main() {
    userFunction emp[100];
    int ch,n;
    bool dataEntered = false;
    bool file = false;
    do{ cout<<"\n";
        cout<<"================================"<<endl;
        cout<<"\n User Function \n";
        cout<<"1.for Input Data \n";
        cout<<"2.for Output Data \n";
        cout<<"3.for sorting Data \n";
        cout<<"4.for Searching Data \n";
        cout<<"5.for Update Data \n";
        cout<<"6.for insert Data \n";
        cout<<"7.for Delete Data \n";
        cout<<"8.for read Data \n";
        cout<<"9.for write Data \n";
        cout<<"10.Exit \n";
        cout<<"================================"<<endl;
        cout<<"Enter your choice: ";
        cin>>ch;
        cout<<"\n";
    switch(ch){
        // case1 : Input Data(important to input data first before using other function)
    	case 1:
        cout<<"Enter amount of Employee:";cin>>n;
    		 for (int i = 0; i < n; i++) {
        	emp[i].inputdata();
   		 	
		}dataEntered = true;
        break;
        // case2 : Output Data
		case 2:
            if (!dataEntered) {
            cout << "No data entered yet. Please input data first." << endl;
        }else{
			for (int i = 0; i < n; i++) {
        	emp[i].outputdata();
    	}
        }
        break;
        // case3 : Sorting Data
    	case 3:
         if (!dataEntered) {
            cout << "No data entered yet. Please input data first." << endl;
        }else{
    		sort_EmployeeID(emp, n);
		    for (int i = 0; i < n; i++) {
		        emp[i].outputdata();
        }
        }
        break;
        // case4 : Searching Data
		case 4:
         if (!dataEntered) {
            cout << "No data entered yet. Please input data first." << endl;
        }else{
			search_EmployeeID(emp, n);
        }
		 break;	
         // case5 : Update Data
    	case 5:
         if (!dataEntered) {
            cout << "No data entered yet. Please input data first." << endl;
        }else{
    		 update_EmployeeName(emp, n);
        }
    	 break;
         // case6 : Insert Data
    	 case 6: 
         if (!dataEntered) {
            cout << "No data entered yet. Please input data first." << endl;
        }else{
    	 	insert_Employee(emp, n,100);

	    cout << "\nFinal Employee List:\n";
	    for (int i = 0; i < n; i++) {
	        emp[i].outputdata();
        }
	    }break;
        // case7 : Delete Data
	    case 7:
         if (!dataEntered) {
            cout << "No data entered yet. Please input data first." << endl;
        }else{
	    	delete_Employee(emp, n);
        }
	     break;
         // case8 : Read Data
         case 8:
         for (int i = 0; i < n; i++)
            emp[i].readFromFile();
            break;
        // case9 : Write Data
         case 9:
          if (!dataEntered) {
            cout << "No data entered yet. Please input data first." << endl;
        }else{
            for (int i = 0; i < n; i++)
                emp[i].writeToFile();
        }
                break;
	     default :
	     	cout<<"Invalid choice!";
			break;
		}
	  }while(ch!=10);
	  return 0;
}