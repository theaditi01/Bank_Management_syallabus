#include <iostream>
#include <fstream>
#include <vector>
#include <limits>
#include <Windows.h>
#include <direct.h> // For CreateDirectory

using namespace std;

// Class representing a Bank account
class Bank {
public:
    string f_name, l_name, ph_no, pan, adhar;
    float amount;

    Bank() : f_name(""), l_name(""), ph_no(""), pan(""), adhar(""), amount(0.0f) {}

    void welcome() 
    {
        cout << "\t\t\t\t\t\tMy Banking System!\t\t\t\t\t\t" << endl;
    }

    void info() 
    {
        cout << "Please enter your first name: "; cin >> f_name;
        cout << "Please enter your last name: "; cin >> l_name;
        cout << "Please enter your phone number: "; cin >> ph_no;
        cout << "Please enter your PAN card number: "; cin >> pan;
        cout << "Please enter your Adhar number: "; cin >> adhar;
        amount = 0.0f;
        cout << endl;
    }

    void display() const 
    {
        cout << "Your first name: " << f_name << endl;
        cout << "Your last name: " << l_name << endl;
        cout << "Your phone number: " << ph_no << endl;
        cout << "Your PAN card number: " << pan << endl;
        cout << "Your Adhar number: " << adhar << endl;
        cout << "Your current amount is: " << amount << endl;
    }
};

void clearInput() 
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() 
{
    int key;
    Bank b;

    do {
        b.welcome();

        cout << "Please select one option from below menu. \n";
        cout << "1. Account Open. \n2. Deposit Amount. \n3. Withdraw Amount. \n4. Check Balance. \n";
        cout << "5. Update Record. \n6. Delete Record. \n7. Search Record. \n8. Exit. \n";
        cout << "Enter your choice: ";
        cin >> key;

        if (cin.fail()) 
        {
            cout << "Invalid input. Please enter a number from 1 to 8.\n";
            clearInput();
            Sleep(2000);
            system("cls");
            continue;
        }

        switch (key) 
        {
            case 1: 
            {
                b.info();
                ofstream f("C:\\Bank_Management_system\\Reg_users.dat", ios::app);
                if (!f)
                {
                    cout << "Error opening file for writing.\n";
                    Sleep(2000);
                    break;
                }
                f << b.f_name << ' ' << b.l_name << ' ' << b.ph_no << ' ' << b.pan << ' ' << b.adhar << ' ' << b.amount << '\n';
                f.close();
                b.display();
                Sleep(3000);
                system("cls");
                break;
            }
            case 2: 
            {
                string pan;
                float amnt;
                cout << "Please enter your PAN: "; cin >>pan;

                ifstream u("C:\\Bank_Management_system\\Reg_users.dat");
                if (!u) 
                {
                    cout << "No records found. Please open an account first.\n";
                    Sleep(3000);
                    break;
                }

                bool found = false;
                ofstream f("C:\\Bank_Management_system\\Reg_users1.dat");
                if (!f) 
                {
                    cout << "Error creating temp file.\n";
                    Sleep(2000);
                    break;
                }

                while (u >> b.f_name >> b.l_name >> b.ph_no >> b.pan >> b.adhar >> b.amount) 
                {
                    if (pan == b.pan) 
                    {
                        found = true;
                        cout << "Name: " << b.f_name << " " << b.l_name << "\nCurrent amount: " << b.amount << endl;
                        cout << "Enter amount to deposit: "; cin >> amnt;

                        while (cin.fail() || amnt < 0) 
                        {
                            cout << "Invalid amount. Enter again: ";
                            clearInput();
                            cin >> amnt;
                        }

                        b.amount += amnt;
                        cout << "Updated amount: " << b.amount << endl;
                    }
                    f << b.f_name << ' ' << b.l_name << ' ' << b.ph_no << ' ' << b.pan << ' ' << b.adhar << ' ' << b.amount << '\n';
                }
                f.close(); u.close();

                if (found) 
                {
                    remove("C:\\Bank_Management_system\\Reg_users.dat");
                    rename("C:\\Bank_Management_system\\Reg_users1.dat", "C:\\Bank_Management_system\\Reg_users.dat");
                } 
                else 
                {
                    cout << "Record not found.\n";
                    remove("C:\\Bank_Management_system\\Reg_users1.dat");
                }

                Sleep(3000);
                system("cls");
                break;
            }
            case 3: 
            {
                string pan;
                float amnt;
                cout << "Please enter your PAN: "; cin >> pan;

                ifstream u("C:\\Bank_Management_system\\Reg_users.dat");
                if (!u) 
                {
                    cout << "No records found.\n";
                    Sleep(3000);
                    break;
                }

                bool found = false;
                ofstream f("C:\\Bank_Management_system\\Reg_users1.dat");
                if (!f) 
                {
                    cout << "Error creating temp file.\n";
                    Sleep(2000);
                    break;
                }

                while (u >> b.f_name >> b.l_name >> b.ph_no >> b.pan >> b.adhar >> b.amount) 
                {
                    if (pan == b.pan) 
                    {
                        found = true;
                        cout << "Name: " << b.f_name << " " << b.l_name << "\nCurrent amount: " << b.amount << endl;

                        do 
                        {
                            cout << "Enter amount to withdraw: "; cin >> amnt;
                            if (cin.fail() || amnt < 0) 
                            {
                                cout << "Invalid amount.\n";
                                clearInput();
                                amnt = -1;
                            } 
                            else if (amnt > b.amount) 
                            {
                                cout << "Insufficient balance.\n";
                            }
                        } while (amnt > b.amount || amnt < 0);

                        b.amount -= amnt;
                        cout << "Updated amount: " << b.amount << endl;
                    }
                    f << b.f_name << ' ' << b.l_name << ' ' << b.ph_no << ' ' << b.pan << ' ' << b.adhar << ' ' << b.amount << '\n';
                }
                f.close(); u.close();

                if (found) 
                {
                    remove("C:\\Bank_Management_system\\Reg_users.dat");
                    rename("C:\\Bank_Management_system\\Reg_users1.dat", "C:\\Bank_Management_system\\Reg_users.dat");
                } else 
                {
                    cout << "Record not found.\n";
                    remove("C:\\Bank_Management_system\\Reg_users1.dat");
                }

                Sleep(3000);
                system("cls");
                break;
            }
            case 4: 
            {
                string pan;
                cout << "Please enter your PAN: "; cin >> pan;

                ifstream u("C:\\Bank_Management_system\\Reg_users.dat");
                if (!u) 
                {
                    cout << "No records found.\n";
                    Sleep(3000);
                    break;
                }

                bool found = false;
                while (u >> b.f_name >> b.l_name >> b.ph_no >> b.pan >> b.adhar >> b.amount) 
                {
                    if  (pan== b.pan) 
                    {
                        b.display();
                        found = true;
                        break;
                    }
                }
                if (!found) 
                {
                    cout << "Record not found.\n";
                }
                u.close();
                Sleep(3000);
                system("cls");
                break;
            }
            case 5: 
            {
                string pan;
                char ke, opt;
                cout << "Please enter your PAN: "; cin >> pan;

                ifstream u("C:\\Bank_Management_system\\Reg_users.dat");
                if (!u) 
                {
                    cout << "Error opening file.\n";
                    Sleep(2000);
                    break;
                }

                bool found = false;
                vector<Bank> records;
                while (u >> b.f_name >> b.l_name >> b.ph_no >> b.pan >> b.adhar >> b.amount) 
                {
                    if (pan == b.pan) 
                    {
                        found = true;
                        b.display();
                        do 
                        {
                            cout << "Update: (f)irst name, (l)ast name, (p)hone, (a)PAN, (c)Adhar: ";
                            cin >> ke;
                            if (ke == 'f') cin >> b.f_name;
                            else if (ke == 'l') cin >> b.l_name;
                            else if (ke == 'p') cin >> b.ph_no;
                            else if (ke == 'a') cin >> b.pan;
                            else if (ke == 'c') cin >> b.adhar;
                            else { cout << "Invalid option.\n"; continue; }
                            cout << "Update another field? (y/n): ";
                            cin >> opt;
                        } while (opt == 'y' || opt == 'Y');
                    }
                    records.push_back(b);
                }
                u.close();

                if (found) 
                {
                    ofstream f("C:\\Bank_Management_system\\Reg_users.dat");
                    for (const auto& rec : records) 
                    {
                        f << rec.f_name << ' ' << rec.l_name << ' ' << rec.ph_no << ' ' << rec.pan << ' ' << rec.adhar << ' ' << rec.amount << '\n';
                    }
                    cout << "Record updated successfully.\n";
                } 
                else 
                {
                    cout << "Record not found.\n";
                }

                Sleep(3000);
                system("cls");
                break;
            }
            case 6: 
            {
                string pan;
                char ke;
                cout << "Please enter your PAN: "; cin >> pan;

                ifstream u("C:\\Bank_Management_system\\Reg_users.dat");
                if (!u) 
                {
                    cout << "Error opening file.\n";
                    Sleep(2000);
                    break;
                }

                bool found = false;
                vector<Bank> records;
                while (u >> b.f_name >> b.l_name >> b.ph_no >> b.pan >> b.adhar >> b.amount) 
                {
                    if (b.pan == pan) 
                    {
                        found = true;
                        cout << "Name: " << b.f_name << " " << b.l_name << "\nCurrent amount: " << b.amount << endl;
                        cout << "Delete this record? (y/n): "; cin >> ke;
                        if (!(ke == 'y' || ke == 'Y')) 
                        {
                            records.push_back(b);
                        }
                    } 
                    else 
                    {
                        records.push_back(b);
                    }
                }
                u.close();

                if (found) 
                {
                    ofstream f("C:\\Bank_Management_system\\Reg_users.dat");
                    for (const auto& rec : records) {
                        f << rec.f_name << ' ' << rec.l_name << ' ' << rec.ph_no << ' ' << rec.pan << ' ' << rec.adhar << ' ' << rec.amount << '\n';
                    }
                    cout << "Record processed.\n";
                } 
                else 
                {
                    cout << "Record not found.\n";
                }

                Sleep(3000);
                system("cls");
                break;
            }
            case 7: 
            {
                string pan;
                cout << "Please enter your PAN: "; cin >> pan;

                ifstream u("C:\\Bank_Management_system\\Reg_users.dat");
                if (!u) 
                {
                    cout << "No records found.\n";
                    Sleep(3000);
                    break;
                }

                bool found = false;
                while (u >> b.f_name >> b.l_name >> b.ph_no >> b.pan >> b.adhar >> b.amount) {
                    if (pan == b.pan) 
                    {
                        b.display();
                        found = true;
                        break;
                    }
                }
                if (!found) 
                {
                    cout << "Record not found.\n";
                }
                u.close();
                Sleep(3000);
                system("cls");
                break;
            }
            case 8: 
            {
                cout << "Exiting program.\n";
                break;
            }
            default: 
            {
                cout << "Invalid option.\n";
                Sleep(2000);
                system("cls");
                break;
            }
        }
    } while (key != 8);

    return 0;
}
