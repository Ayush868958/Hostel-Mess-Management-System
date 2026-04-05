#include<iostream>
#include<string>
#include<limits>
using namespace std;

class Student {
private:
    string name;
    int roll_number;
    int breakfast, lunch, dinner;

public:
    Student(){
        breakfast = lunch = dinner = 0;
    }

    void setdata(){
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); 

        cout<<"\nEnter Name: ";
        getline(cin, name);

        cout<<"Enter Roll Number: ";
        cin>>roll_number;
    }

    void display(){
        cout<<"\n----------------------";
        cout<<"\nName: "<<name;
        cout<<"\nRoll No: "<<roll_number;
        cout<<"\nBreakfast: "<<breakfast;
        cout<<"\nLunch: "<<lunch;
        cout<<"\nDinner: "<<dinner;
        cout<<"\nTotal Meals: "<<getMeals()<<endl;
    }

    void addMeal(){
        int choice;
        cout<<"\n1. Breakfast\n2. Lunch\n3. Dinner\nEnter choice: ";
        cin>>choice;

        if(choice == 1) breakfast++;
        else if(choice == 2) lunch++;
        else if(choice == 3) dinner++;
        else cout<<"Invalid choice!";
    }

    int getMeals(){
        return breakfast + lunch + dinner;
    }

    int getRoll(){
        return roll_number;
    }

    void update(){
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); 

        cout<<"Enter new name: ";
        getline(cin, name);
    }
};

class Mess {
private:
    string mess_name;
    float cost_per_meal;

public:
    void setMess(){
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); 

        cout<<"Enter Mess Name: ";
        getline(cin, mess_name);

        cout<<"Enter Cost per Meal: ";
        cin>>cost_per_meal;
    }

    void displayMess(){
        cout<<"\nMess Name: "<<mess_name;
        cout<<"\nCost per Meal: "<<cost_per_meal<<endl;
    }

    float getCost(){
        return cost_per_meal;
    }
};


int searchStudent(Student s[], int n, int roll){
    for(int i=0; i<n; i++){
        if(s[i].getRoll() == roll){
            return i;
        }
    }
    return -1;
}


void deleteStudent(Student s[], int &n, int index){
    for(int i=index; i<n-1; i++){
        s[i] = s[i+1];
    }
    n--;
}


float calculateBill(int meals, float cost){
    float bill = meals * cost;
    if(meals > 100){
        bill += 200;
    }
    return bill;
}

int main(){
    Student s[50];
    Mess m;

    int n = 0;
    int choice, roll, index;

    cout<<"\n===== HOSTEL MESS MANAGEMENT SYSTEM =====\n";

    m.setMess();  

    do{
        cout<<"\n\n------ MENU ------";
        cout<<"\n1. Add Student";
        cout<<"\n2. Display All Students";
        cout<<"\n3. Add Meal";
        cout<<"\n4. Calculate Bill";
        cout<<"\n5. Update Student";
        cout<<"\n6. Delete Student";
        cout<<"\n7. Display Mess Details";
        cout<<"\n8. Exit";

        cout<<"\nEnter choice: ";
        cin>>choice;

        switch(choice){

            case 1:
                if(n < 50){
                    s[n].setdata();
                    n++;
                } else {
                    cout<<"Limit reached!";
                }
                break;

            case 2:
                if(n == 0){
                    cout<<"No students!";
                } else {
                    for(int i=0; i<n; i++){
                        s[i].display();
                    }
                }
                break;

            case 3:
                cout<<"Enter Roll Number: ";
                cin>>roll;
                index = searchStudent(s, n, roll);

                if(index != -1){
                    s[index].addMeal();
                } else {
                    cout<<"Student not found!";
                }
                break;

            case 4:
                cout<<"Enter Roll Number: ";
                cin>>roll;
                index = searchStudent(s, n, roll);

                if(index != -1){
                    float bill = calculateBill(s[index].getMeals(), m.getCost());
                    cout<<"Total Bill = "<<bill<<endl;
                } else {
                    cout<<"Student not found!";
                }
                break;

            case 5:
                cout<<"Enter Roll Number: ";
                cin>>roll;
                index = searchStudent(s, n, roll);

                if(index != -1){
                    s[index].update();
                } else {
                    cout<<"Student not found!";
                }
                break;

            case 6:
                cout<<"Enter Roll Number: ";
                cin>>roll;
                index = searchStudent(s, n, roll);

                if(index != -1){
                    deleteStudent(s, n, index);
                    cout<<"Student deleted!";
                } else {
                    cout<<"Student not found!";
                }
                break;

            case 7:
                m.displayMess();
                break;

            case 8:
                cout<<"Exiting...";
                break;

            default:
                cout<<"Invalid choice!";
        }

    }while(choice != 8);

    return 0;
}