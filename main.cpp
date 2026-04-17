#include<iostream>
#include<fstream>
#include<cctype>
#include<iomanip>

using namespace std;

/**
 * @class Account
 * @brief Represents a bank account with basic details and operations.
 * 
 * This class demonstrates Object-Oriented Programming concepts:
 * - Encapsulation: Data members are private, accessed via public methods.
 * - Classes and Objects: Blueprint for creating account instances.
 */
class Account {
    int acno;           // Account number
    char name[50];      // Account holder name
    int deposit;        // Balance amount
    char type;          // Type of account (S/C)

public:
    // Function to get data from user and initialize attributes
    void create_account();    
    
    // Function to display account details on the console
    void show_account() const; 
    
    // Function to modify existing data members
    void modify();            
    
    // Function to add amount to balance
    void dep(int x);            
    
    // Function to subtract amount from balance
    void draw(int x);           
    
    // Function to display data in a row for reports
    void report() const;      
    
    // Getter functions (Encapsulation)
    int retacno() const;      
    int retdeposit() const;   
    char rettype() const;     
};

void Account::create_account() {
    cout << "\nEnter The account No. : ";
    cin >> acno;
    cout << "\nEnter The Name of The account Holder : ";
    cin.ignore();
    cin.getline(name, 50);
    cout << "\nEnter Type of The account (S/C) : ";
    cin >> type;
    type = toupper(type);
    cout << "\nEnter The Initial amount (>=500 for Saving and >=1000 for current) : ";
    cin >> deposit;
    cout << "\n\nAccount Created Successfully!";
}

void Account::show_account() const {
    cout << "\nAccount No.      : " << acno;
    cout << "\nAccount Holder   : " << name;
    cout << "\nType of Account  : " << type;
    cout << "\nBalance amount   : " << deposit;
}

void Account::modify() {
    cout << "\nAccount No. : " << acno;
    cout << "\nModify Account Holder Name : ";
    cin.ignore();
    cin.getline(name, 50);
    cout << "\nModify Type of Account : ";
    cin >> type;
    type = toupper(type);
    cout << "\nModify Balance amount : ";
    cin >> deposit;
}

void Account::dep(int x) {
    deposit += x;
}

void Account::draw(int x) {
    deposit -= x;
}

void Account::report() const {
    cout << left << setw(10) << acno << setw(20) << name << setw(10) << type << setw(10) << deposit << endl;
}

int Account::retacno() const {
    return acno;
}

int Account::retdeposit() const {
    return deposit;
}

char Account::rettype() const {
    return type;
}

// Global Function Prototypes
void write_account();            // Saves a new record to the binary file
void display_sp(int);            // Displays details of a specific account
void modify_account(int);        // Modifies an existing record in the file
void delete_account(int);        // Deletes a record from the file
void display_all();              // Lists all accounts in the file
void deposit_withdraw(int, int); // Handles deposit and withdrawal transactions
void intro();                    // Displays the application introduction screen

int main() {
    char ch;
    int num;
    intro();
    
    do {
        system("cls"); // Clears the terminal screen (Windows specific)
        cout << "\n\n================================";
        cout << "\n    BANK MANAGEMENT SYSTEM";
        cout << "\n================================";
        cout << "\n\n\tMAIN MENU";
        cout << "\n\n\t01. NEW ACCOUNT";
        cout << "\n\n\t02. DEPOSIT AMOUNT";
        cout << "\n\n\t03. WITHDRAW AMOUNT";
        cout << "\n\n\t04. BALANCE ENQUIRY";
        cout << "\n\n\t05. ALL ACCOUNT HOLDER LIST";
        cout << "\n\n\t06. CLOSE AN ACCOUNT";
        cout << "\n\n\t07. MODIFY AN ACCOUNT";
        cout << "\n\n\t08. EXIT";
        cout << "\n\n\tSelect Your Option (1-8): ";
        cin >> ch;
        system("cls");
        
        switch (ch) {
            case '1':
                write_account();
                break;
            case '2':
                cout << "\n\n\tEnter The account No. : "; cin >> num;
                deposit_withdraw(num, 1);
                break;
            case '3':
                cout << "\n\n\tEnter The account No. : "; cin >> num;
                deposit_withdraw(num, 2);
                break;
            case '4':
                cout << "\n\n\tEnter The account No. : "; cin >> num;
                display_sp(num);
                break;
            case '5':
                display_all();
                break;
            case '6':
                cout << "\n\n\tEnter The account No. : "; cin >> num;
                delete_account(num);
                break;
            case '7':
                cout << "\n\n\tEnter The account No. : "; cin >> num;
                modify_account(num);
                break;
            case '8':
                cout << "\n\n\tThanks for using bank management system. Goodbye!";
                break;
            default: 
                cout << "\aInvalid Selection!";
        }
        cout << "\n\nPress Enter to continue...";
        cin.ignore();
        cin.get();
    } while (ch != '8');
    
    return 0;
}

// Function to write account data to a binary file
void write_account() {
    Account ac;
    ofstream outFile;
    // ios::app ensures we append to the file rather than overwriting it
    outFile.open("account.dat", ios::binary | ios::app);
    ac.create_account();
    // reinterpret_cast converts the object to a character stream for writing
    outFile.write(reinterpret_cast<char*> (&ac), sizeof(Account));
    outFile.close();
}

// Function to read specific record from file
void display_sp(int n) {
    Account ac;
    bool flag = false;
    ifstream inFile;
    inFile.open("account.dat", ios::binary);
    if (!inFile) {
        cout << "Error opening file! Program may be missing account.dat.";
        return;
    }
    cout << "\nBALANCE DETAILS\n";
    while (inFile.read(reinterpret_cast<char*> (&ac), sizeof(Account))) {
        if (ac.retacno() == n) {
            ac.show_account();
            flag = true;
        }
    }
    inFile.close();
    if (flag == false)
        cout << "\n\nAccount number does not exist!";
}

// Function to modify existing record in file
void modify_account(int n) {
    bool found = false;
    Account ac;
    fstream File;
    File.open("account.dat", ios::binary | ios::in | ios::out);
    if (!File) {
        cout << "Error opening file!";
        return;
    }
    while (!File.eof() && found == false) {
        File.read(reinterpret_cast<char*> (&ac), sizeof(Account));
        if (ac.retacno() == n) {
            ac.show_account();
            cout << "\n\nEnter The New Details of account" << endl;
            ac.modify();
            // Move pointer back by one object size to overwrite the current record
            int pos = (-1) * static_cast<int>(sizeof(Account));
            File.seekp(pos, ios::cur);
            File.write(reinterpret_cast<char*> (&ac), sizeof(Account));
            cout << "\n\n\t Record Updated";
            found = true;
        }
    }
    File.close();
    if (found == false)
        cout << "\n\n Record Not Found ";
}

// Function to delete record from file
void delete_account(int n) {
    Account ac;
    ifstream inFile;
    ofstream outFile;
    inFile.open("account.dat", ios::binary);
    if (!inFile) {
        cout << "Error opening file!";
        return;
    }
    // Create a temporary file and copy everything EXCEPT the record to delete
    outFile.open("Temp.dat", ios::binary);
    inFile.seekg(0, ios::beg);
    while (inFile.read(reinterpret_cast<char*> (&ac), sizeof(Account))) {
        if (ac.retacno() != n) {
            outFile.write(reinterpret_cast<char*> (&ac), sizeof(Account));
        }
    }
    inFile.close();
    outFile.close();
    remove("account.dat");           // Delete original file
    rename("Temp.dat", "account.dat"); // Rename temp to original
    cout << "\n\n\tRecord Deleted Successfully!";
}

// Function to list all records in file
void display_all() {
    Account ac;
    ifstream inFile;
    inFile.open("account.dat", ios::binary);
    if (!inFile) {
        cout << "Error opening file!";
        return;
    }
    cout << "\n\n\t\tACCOUNT HOLDER LIST\n\n";
    cout << "============================================================\n";
    cout << left << setw(10) << "A/c no." << setw(20) << "NAME" << setw(10) << "Type" << setw(10) << "Balance" << endl;
    cout << "============================================================\n";
    while (inFile.read(reinterpret_cast<char*> (&ac), sizeof(Account))) {
        ac.report();
    }
    inFile.close();
}

// Function to handle deposit/withdrawal
void deposit_withdraw(int n, int option) {
    int amt;
    bool found = false;
    Account ac;
    fstream File;
    File.open("account.dat", ios::binary | ios::in | ios::out);
    if (!File) {
        cout << "Error opening file!";
        return;
    }
    while (!File.eof() && found == false) {
        File.read(reinterpret_cast<char*> (&ac), sizeof(Account));
        if (ac.retacno() == n) {
            ac.show_account();
            if (option == 1) {
                cout << "\n\n\tTO DEPOSIT AMOUNT ";
                cout << "\n\nEnter The amount to be deposited: ";
                cin >> amt;
                ac.dep(amt);
            }
            if (option == 2) {
                cout << "\n\n\tTO WITHDRAW AMOUNT ";
                cout << "\n\nEnter The amount to be withdraw: ";
                cin >> amt;
                int bal = ac.retdeposit() - amt;
                // Validation for minimum balance requirements
                if ((bal < 500 && ac.rettype() == 'S') || (bal < 1000 && ac.rettype() == 'C'))
                    cout << "\nInsufficient balance! Minimum maintenance balance required.";
                else
                    ac.draw(amt);
            }
            int pos = (-1) * static_cast<int>(sizeof(Account));
            File.seekp(pos, ios::cur);
            File.write(reinterpret_cast<char*> (&ac), sizeof(Account));
            cout << "\n\n\t Record Updated";
            found = true;
        }
    }
    File.close();
    if (found == false)
        cout << "\n\n Record Not Found ";
}

// Introduction function
void intro() {
    cout << "\n\n\n\t  BANK";
    cout << "\n\n\tMANAGEMENT";
    cout << "\n\n\t  SYSTEM";
    cout << "\n\n\n\nMADE BY : ANTIGRAVITY AI";
    cout << "\n\nUNIVERSITY : GOOGLE DEEPMIND";
    cout << "\n\nPress Enter to continue...";
    cin.get();
}
