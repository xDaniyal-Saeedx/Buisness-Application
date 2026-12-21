#include <iostream>
#include <conio.h>
#include <iomanip>
#include <fstream>
#include <string>
#include <windows.h>

using namespace std;

void setColor(int colorCode);

int count = 2;
int itemcount = 0;
int cartitemcount = 0;
int ordercount = 0;
string currentuser = "";

void itemsincart();

void deleteitems();
void additems();
void showitems();
void changeprice();

void allorders();
void addtocart();
void placeorder();
void removefromcart();
void myorder();

string Acurrentusers[500];
string Aorders[500];
float Agrandtotals[500];
float Aprices[500] = {500, 300};
int Aitemquantity[500] = {3, 5};
string Aitems[500];
string Ausername[500] = {"dan", "hell"};
string Apassword[500] = {"dan", "1234"};
string Arole[500] = {"admin", "user"};
string Acartitems[500];
float Acartprices[500];

string password();
string username();
string role();
int userindex(string username);

void signup(string user, string pass, string role);
string signin(string user, string pass);
bool checkusername(string user);
bool checkcartitem(string item);
string getfield(string line, int field);
void load();
void loaditems();
string lower(string word);
string upper(string word);

void menu();
void guest();
void admin();
void user();
void adminmenu();
void usermenu();

void admininterface();
void userinterface();
int userchat();
int adminchat();

int main()
{
    string choice;
    load();
    loaditems();
    while (true)
    {
        system("cls");
        setColor(11);
        guest();
        setColor(14);
        menu();
        setColor(15);

        cin >> choice;
        cin.ignore();
        if (choice == "1")
        {
            string user = username();
            if (checkusername(user))
            {
                setColor(12);
                cout << "Username already exist\nSign up unsucceful";
                setColor(15);
                getch();
            }
            else
            {
                string pass = password();
                if (pass.length() >= 8)
                {
                    string userrole = role();
                    signup(user, pass, userrole);
                }
                else
                {
                    setColor(12);
                    cout << "Sign Up Unsucceful" << endl;
                    cout << "Password Should be atlest 8-digits" << endl;
                    getch();
                }
            }
        }
        else if (choice == "2")
        {
            string user = username();
            string pass = password();
            string interfac = signin(user, pass);
            if (interfac == "admin")
            {
                admininterface();
            }
            else if (interfac == "user")
            {
                userinterface();
            }
        }
        else if (choice == "3")
        {
            break;
        }
        else
        {
            setColor(12);
            cout << "Choose valid option";
            setColor(15);
            getch();
        }
    }

    return 0;
}

string password()
{
    string pass;
    cout << "Enter your password: ";
    getline(cin, pass);
    return pass;
}

string username()
{
    string user;
    cout << "Enter your username: ";
    getline(cin, user);
    return lower(user);
}
string role()
{
    string role;
    cout << "Enter your role (admin/user): ";

    while (true)
    {
        cin >> role;
        role = lower(role);
        if (role == "admin" or role == "user")
        {
            return role;
        }
        else
        {
            setColor(12);
            cout << "Select from above roles:";
            setColor(15);
            getch();
        }
    }
}

void signup(string user, string pass, string role)
{

    fstream f;
    f.open("credentials.txt", ios::app);
    Ausername[count] = lower(user);
    Apassword[count] = pass;
    Arole[count] = role;
    f << Ausername[count] << "," << Apassword[count] << "," << Arole[count] << endl;
    count++;
    system("cls");
    setColor(10);
    cout << "Successfuly signed up" << endl;
    setColor(15);
    getch();
}
string signin(string user, string pass)
{
    user = lower(user);
    for (int i = 0; i < count; i++)
    {
        if (lower(Ausername[i]) == user and Apassword[i] == pass and lower(Arole[i]) == "admin")
        {
            currentuser = lower(Ausername[i]);
            setColor(14);
            cout << "Welcome Admin";
            setColor(15);
            getch();
            return "admin";
        }
        else if (lower(Ausername[i]) == user and Apassword[i] == pass and lower(Arole[i]) == "user")
        {
            currentuser = lower(Ausername[i]);
            setColor(14);
            cout << "Welcome user";
            setColor(15);
            getch();
            return "user";
        }
    }

    setColor(12);
    cout << "Sign in unsuccessful";
    setColor(15);
    getch();
    return "none";
}

void guest()
{
    cout << "############################################\n";
    cout << "#                                          #\n";
    cout << "#               C R E S T                  #\n";
    cout << "#        SALES MANAGEMENT SYSTEM           #\n";
    cout << "#                                          #\n";
    cout << "#          [ ROLE: GUEST VIEW ]            #\n";
    cout << "#          .. PREVIEW MODE ONLY ..         #\n";
    cout << "#                                          #\n";
    cout << "############################################\n";
}
void admin()
{
    cout << "############################################\n";
    cout << "#                                          #\n";
    cout << "#               C R E S T                  #\n";
    cout << "#        SALES MANAGEMENT SYSTEM           #\n";
    cout << "#                                          #\n";
    cout << "#          [ ROLE: ADMIN VIEW ]            #\n";
    cout << "#          .. FULL ACCESS MODE ..          #\n";
    cout << "#                                          #\n";
    cout << "############################################\n";
}
void user()
{
    cout << "############################################\n";
    cout << "#                                          #\n";
    cout << "#               C R E S T                  #\n";
    cout << "#        SALES MANAGEMENT SYSTEM           #\n";
    cout << "#                                          #\n";
    cout << "#          [ ROLE: USER VIEW ]             #\n";
    cout << "#                                          #\n";
    cout << "#                                          #\n";
    cout << "#####################U#######################\n";
}
void menu()
{
    setColor(14);
    cout << "1. signup" << endl;
    cout << "2. signin" << endl;
    cout << "3. exit" << endl;
    setColor(15);
    cout << "Enter choice:";
}
bool checkusername(string user)
{
    user = lower(user);
    for (int i = 0; i < count; i++)
    {
        if (user == lower(Ausername[i]))
        {
            return true;
        }
    }
    return false;
}

void admininterface()
{
    int choice2;
    while (true)
    {
        system("cls");
        setColor(11);
        admin();
        adminmenu();
        setColor(15);
        setColor(14);
        cout << "Your choice:";
        setColor(15);
        cin >> choice2;
        cin.ignore();
        setColor(15);
        if (choice2 == 1)
        {
            changeprice();
        }
        else if (choice2 == 2)
        {
            additems();
            system("cls");
        }
        else if (choice2 == 3)
        {
            system("cls");
            setColor(11);
            cout << "Show Items" << endl
                 << endl;
            setColor(15);
            showitems();
            setColor(14);
            cout << "Press any button for admin-menu";
            setColor(15);
            getch();
            system("cls");
        }
        else if (choice2 == 4)
        {
            system("cls");
            deleteitems();
        }
        else if (choice2 == 5)
        {
            system("cls");
            allorders();
        }
        else if (choice2 == 7)
        {
            break;
        }
        else if (choice2 == 6)
        {
            adminchat();
        }
    }
}
void adminmenu()
{
    setColor(14);
    cout << "1. Change Price" << endl;
    cout << "2. Add Items" << endl;
    cout << "3. Show Items" << endl;
    cout << "4. Delete Items" << endl;
    cout << "5. All Orders" << endl;
    cout << "6. Chat with Users" << endl;
    cout << "7. Log Out" << endl;
    setColor(15);
}

void additems()
{
    string item;
    float price;

    while (true)
    {
        system("cls");
        setColor(11);
        cout << "Add Items" << endl
             << endl;
        setColor(15);
        showitems();
        setColor(14);
        cout << "Add item or enter c for admin-menu: ";
        setColor(15);
        getline(cin, item);
        item = lower(item);
        if (item == "c")
        {
            break;
        }
        bool exist = false;
        for (int i = 0; i < itemcount; i++)
        {
            if (Aitems[i] == item)
            {
                exist = true;
                break;
            }
        }
        if (exist)
        {
            setColor(12);
            cout << "Item already exist";
            setColor(15);
            getch();
        }
        else
        {
            setColor(14);
            cout << "Set item-price:";
            setColor(15);
            cin >> price;
            cin.ignore();

            Aitems[itemcount] = item;
            Aprices[itemcount] = price;
            fstream f;
            f.open("items&prices.txt", ios::app);
            f << item << "," << price << endl;
            f.close();

            itemcount++;
            setColor(10);
            cout << "Item added successfully";
            setColor(15);
            getch();
        }
    }
}

void showitems()
{
    setColor(14);
    cout << left << setw(25) << "Item-name" << setw(20) << "Item-price" << endl;
    setColor(11);
    cout << "_________________________________________________________" << endl
         << endl;
    for (int i = 0; i < itemcount; i++)
    {
        if (Aitems[i] == "removed")
        {
            continue;
        }
        cout << left << setw(25) << Aitems[i] << setw(20) << Aprices[i] << endl;
    }
    cout << "_________________________________________________________" << endl;
}

void changeprice()
{
    string item;
    float newprice;

    system("cls");
    while (true)
    {
        system("cls");
        setColor(11);
        cout << "Change Item Prices" << endl
             << endl;
        setColor(15);
        showitems();
        setColor(14);
        cout << "Enter item-name to reprice or c to for admin-menu:";
        setColor(15);
        getline(cin, item);
        item = lower(item);
        if (item == "c")
        {
            break;
        }
        for (int i = 0; i < itemcount; i++)
        {
            if (item == lower(Aitems[i]))
            {
                setColor(11);
                cout << "Previous price:" << Aprices[i] << endl;
                setColor(14);
                cout << "Enter new price:";
                setColor(15);
                cin >> newprice;
                cin.ignore();
                Aprices[i] = newprice;
                setColor(10);
                cout << "Price updated successfully" << endl;
                setColor(15);
                getch();
                fstream f;
                f.open("items&prices.txt", ios::out);

                for (int i = 0; i < itemcount; i++)
                {
                    if (Aitems[i] == "removed")
                    {
                        continue;
                    }
                    f << Aitems[i] << "," << Aprices[i] << endl;
                }
                f.close();
            }
        }
    }
}

void deleteitems()
{
    string item;
    system("cls");
    while (true)
    {
        system("cls");
        setColor(11);
        cout << "Delete Items" << endl
             << endl;
        setColor(15);
        showitems();
        setColor(14);
        cout << "Enter item-name to delete or c to for admin-menu:";
        setColor(15);
        getline(cin, item);
        item = lower(item);
        if (item == "c")
        {
            break;
        }
        for (int i = 0; i <= itemcount; i++)
        {
            if (item == lower(Aitems[i]))
            {
                Aitems[i] = "removed";
                Aprices[i] = 0;
                setColor(10);
                cout << "Removed successfully" << endl;
                setColor(15);
                getch();
            }
            fstream f;
            f.open("items&prices.txt", ios::out);

            for (int i = 0; i < itemcount; i++)
            {
                if (Aitems[i] == "removed")
                {
                    continue;
                }
                f << Aitems[i] << "," << Aprices[i] << endl;
            }
        }
    }
}

void userinterface()
{
    int choice;
    while (true)
    {
        system("cls");
        setColor(11);
        user();
        usermenu();
        setColor(15);
        cout << "Your Choice:";
        cin >> choice;
        cin.ignore();
        setColor(15);
        if (choice == 1)
        {
            addtocart();
        }
        else if (choice == 2)
        {
            removefromcart();
        }
        else if (choice == 3)
        {
            placeorder();
        }
        else if (choice == 5)
        {
            myorder();
        }
        else if (choice == 4)
        {
            userchat();
        }
        else if (choice == 6)
        {
            break;
        }
        else
        {
            setColor(12);
            cout << "Select from above options";
            setColor(15);
        }
    }
}
void usermenu()
{
    setColor(14);
    cout << endl;
    cout << "1.Add to Cart" << endl;
    cout << "2.Remove from Cart" << endl;
    cout << "3.Place Order" << endl;
    cout << "4.Chat with Admin" << endl;
    cout << "5.My Orders" << endl;
    cout << "6.Log Out" << endl;
    cout << endl;
}
void addtocart()
{
    string item;
    int quantity;
    system("cls");
    setColor(11);
    showitems();
    while (true)
    {
        setColor(14);
        cout << "Add you item or enter c to escape:";
        setColor(15);
        getline(cin, item);
        item = lower(item);
        if (item == "c")
        {
            break;
        }
        if (checkcartitem(item))
        {
            cout << "Item quantity:";
            cin >> quantity;
            cin.ignore();

            Acartitems[cartitemcount] = item;
            Aitemquantity[cartitemcount] = quantity;
            Acartprices[cartitemcount] = 0;
            for (int i = 0; i < itemcount; i++)
            {
                if (lower(Aitems[i]) == item)
                {
                    Acartprices[cartitemcount] = Aprices[i];
                    break;
                }
            }
            cartitemcount++;
            setColor(10);
            cout << "Succefully added" << endl;
            setColor(15);
            getch();
        }
        else
        {
            setColor(12);
            cout << "Currently not available";
            setColor(15);
            getch();
            cout << endl;
        }
    }
}
void placeorder()
{
    string summary = "";
    string line;
    float grandtotal = 0;
    string choice;
    itemsincart();
    cout << endl
         << endl;
    cout << "Do you want to confirm order[y/n]:";
    getline(cin, choice);
    choice = lower(choice);
    if (choice == "n" or choice == "no")
    {
        getch();
    }
    else if (choice == "y" or choice == "yes")
    {

        for (int i = 0; i < cartitemcount; i++)
        {

            if (Acartitems[i] == "removed")
            {
                continue;
            }

            summary += Acartitems[i] + "x" + to_string(Aitemquantity[i]) + "|" + (to_string(Acartprices[i] * Aitemquantity[i])) + ",";
            grandtotal += Acartprices[i] * Aitemquantity[i];
        }
        int userordernumber = 1;
        fstream f;
        f.open("order.txt", ios::in);
        while (getline(f, line))
        {
            if (lower(getfield(line, 1)) == currentuser)
            {
                userordernumber++;
            }
        }
        f.close();

        Acurrentusers[ordercount] = currentuser;
        Agrandtotals[ordercount] = grandtotal;
        Aorders[ordercount] = summary;
        for (int i = 0; i < cartitemcount; i++)
        {
            Acartitems[i] = "";
            Acartprices[i] = 0;
            Aitemquantity[i] = 0;
        }
        cartitemcount = 0;

        setColor(10);
        cout << "Order placed succesfully" << endl;
        setColor(15);
        f.open("order.txt", ios::app);
        f << currentuser << "," << userordernumber << "," << Aorders[ordercount] << "Grand Total:" << Agrandtotals[ordercount] << endl;
        f.close();
        ordercount++;
        getch();
    }
    else
    {

        getch();
    }
}

void removefromcart()
{
    string item;

    while (true)
    {
        system("cls");
        itemsincart();
        cout << "Enter item-name to delete or c to for admin-menu:";
        getline(cin, item);
        item = lower(item);
        if (item == "c")
        {
            break;
        }
        for (int i = 0; i <= cartitemcount; i++)
        {
            if (item == lower(Acartitems[i]))
            {
                Acartitems[i] = "removed";
                Acartprices[i] = 0;
                setColor(10);
                cout << "Removed successfully" << endl;
                setColor(15);
                getch();
            }
        }
    }
}

bool checkcartitem(string item)
{
    item = lower(item);
    for (int i = 0; i <= itemcount; i++)
    {
        if (lower(Aitems[i]) == item)
        {
            return true;
        }
    }
    return false;
}

void itemsincart()
{
    float grandtotal = 0;
    setColor(14);
    cout << left << setw(25) << "Item-name" << setw(20) << "Item-price" << setw(20) << "Item-quantity" << setw(20) << "Total" << endl;
    setColor(11);
    cout << "______________________________________________________________________________________________________________________" << endl
         << endl;
    for (int i = 0; i < cartitemcount; i++)
    {
        if (Acartitems[i] == "removed")
        {
            continue;
        }

        cout << left << setw(25) << Acartitems[i] << setw(20) << Acartprices[i] << setw(20) << Aitemquantity[i] << setw(20) << Acartprices[i] * Aitemquantity[i] << endl;
        grandtotal += Acartprices[i] * Aitemquantity[i];
    }
    cout << "_______________________________________________________________________________________________________________________" << endl;
    cout << "GRAND TOTAL:" << grandtotal << endl;
}

void load()
{
    fstream f;
    string line;
    f.open("credentials.txt", ios::in);
    while (getline(f, line))
    {
        Ausername[count] = lower(getfield(line, 1));
        Apassword[count] = getfield(line, 2);
        Arole[count] = lower(getfield(line, 3));
        count++;
    }

    f.close();
}
string getfield(string line, int field)
{
    string result;
    int countcomma = 0;
    for (int j = 0; j < line.length(); j++)
    {
        if (line[j] == ',')
        {
            countcomma++;
        }
        else if (countcomma == field - 1)
        {
            result += line[j];
        }
    }
    return result;
}

string lower(string word)
{
    string result = "";
    for (char ch : word)
    {
        if (ch >= 65 and ch <= 90)
        {
            ch += 32;
        }
        result += ch;
    }
    return result;
}
int userchat()
{
    string userchat;
    string line;
    fstream f;
    while (true)
    {
        system("cls");
        setColor(14);
        cout << "CHAT PORTAL" << endl;
        setColor(11);
        cout << "(type "
                "exit"
                " to return to menu)"
             << endl;
        setColor(14);
        cout << "___________________" << endl;

        f.open("chat.txt", ios::in);
        setColor(14);
        while (getline(f, line))
        {
            if (lower(getfield(line, 1)) == currentuser and lower(getfield(line, 2)) == "admin")
            {
                setColor(11);
                cout << currentuser;
                setColor(15);
                cout << ": ";
                setColor(15);
                cout << getfield(line, 3) << endl;
            }
            if (lower(getfield(line, 2)) == currentuser and lower(getfield(line, 1)) == "admin")
            {
                setColor(9);
                cout << "Admin";
                setColor(15);
                cout << ": ";
                setColor(14);
                cout << getfield(line, 3) << endl;
            }
        }
        f.close();

        setColor(14);
        cout << currentuser << ": ";
        setColor(15);
        getline(cin, userchat);

        if (userchat == "exit")
        {
            return 0;
        }
        f.open("chat.txt", ios::app);
        f << currentuser << "," << "Admin" << "," << userchat << endl;
        f.close();
    }
}
int adminchat()
{
    system("cls");
    string adminchat;
    string line;
    int usernum = 1;
    string username;
    fstream f;
    setColor(14);
    cout << "WHOM TO CHAT WITH?" << endl;
    setColor(11);
    for (int i = 0; i < count; i++)
    {
        if (Arole[i] == "user")
        {
            cout << usernum << ") " << upper(Ausername[i]) << endl;
            usernum++;
        }
    }
    setColor(14);
    cout << "Chat With: ";
    getline(cin, username);
    username = lower(username);

    if (checkusername(username))
    {
        while (true)
        {
            system("cls");
            setColor(14);
            cout << "CHAT PORTAL" << endl;

            setColor(11);
            cout << "(type "
                    "exit"
                    " to return to menu)"
                 << endl;
            setColor(14);
            cout << "___________________" << endl;

            f.open("chat.txt", ios::in);
            setColor(11);
            while (getline(f, line))
            {
                setColor(9);
                if (lower(getfield(line, 1)) == username and lower(getfield(line, 2)) == "admin")
                {
                    setColor(11);
                    cout << username;
                    setColor(15);
                    cout << ": ";
                    setColor(15);
                    cout << getfield(line, 3) << endl;
                }
                else if (lower(getfield(line, 2)) == username and lower(getfield(line, 1)) == "admin")
                {
                    setColor(9);
                    cout << "Admin";
                    setColor(15);
                    cout << ": ";
                    setColor(14);
                    cout << getfield(line, 3) << endl;
                }
            }
            f.close();

            setColor(9);
            cout << "Admin" << ": ";
            setColor(15);
            getline(cin, adminchat);

            if (adminchat == "exit")
            {
                return 0;
            }
            f.open("chat.txt", ios::app);
            f << "Admin" << "," << username << "," << adminchat << endl;
            f.close();
        }
    }
    else
    {
        setColor(12);
        cout << "User not found" << endl;
        setColor(15);
        getch();
    }
}
void loaditems()
{
    string line;
    fstream f;
    f.open("items&prices.txt", ios::in);
    while (getline(f, line))
    {
        Aitems[itemcount] = getfield(line, 1);
        Aprices[itemcount] = stof(getfield(line, 2));
        itemcount++;
    }

    f.close();
}

void myorder()
{
    string line;
    fstream f;
    system("cls");
    cout << upper(currentuser) << "'s all orders" << endl
         << "_________________________________________" << endl
         << endl;

    f.open("order.txt", ios::in);
    while (getline(f, line))
    {
        if (lower(getfield(line, 1)) == lower(currentuser))
        {
            setColor(12);
            cout << "Order - ";
            setColor(9);
            cout << getfield(line, 2) << endl;
            setColor(12);
            cout << "Username: ";
            setColor(9);
            cout << getfield(line, 1) << endl;
            setColor(15);
            for (int i = 3; getfield(line, i) != ""; i++)
            {
                if (getfield(line, i + 1) == "")
                {
                    setColor(14);
                }
                cout << getfield(line, i) << endl;
            }
            cout << endl;
        }
        {
        }
    }

    setColor(11);
    cout << "_________________________________________" << endl;
    f.close();
    getch();
}

void setColor(int colorCode)
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, colorCode);
}

int userindex(string username)
{
    username = lower(username);
    for (int i = 0; i < count; i++)
    {
        if (lower(Ausername[i]) == username)
        {
            return i;
        }
    }
}

void allorders()
{
    string line;
    fstream f;
    int allordercount = 1;
    system("cls");
    setColor(14);
    cout << "All orders" << endl;
    setColor(11);
    cout << "_________________________________________" << endl
         << endl;

    f.open("order.txt", ios::in);
    while (getline(f, line))
    {
        {
            setColor(12);
            cout << "Order-";
            setColor(9);
            cout << allordercount << endl;
            setColor(12);
            cout << "Username:";
            setColor(9);
            cout << getfield(line, 1) << endl;
            setColor(15);
            for (int i = 3; getfield(line, i) != ""; i++)
            {
                if (getfield(line, i + 1) == "")
                {
                    setColor(14);
                }
                cout << getfield(line, i) << endl;
            }
            cout << endl;
            allordercount++;
        }
    }

    setColor(11);
    cout << "_________________________________________" << endl;
    f.close();
    getch();
}

string upper(string word)
{
    string result = "";
    for (char ch : word)
    {
        if (ch >= 97 and ch <= 122)
        {
            ch -= 32;
        }
        result += ch;
    }
    return result;
}
