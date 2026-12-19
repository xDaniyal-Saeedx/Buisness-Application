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
int ordercount=0;
string currentuser="";

void itemsincart();

void orders();
void deleteitems();
void additems();
void showitems();
void changeprice();

void addtocart();
void placeorder();
void removefromcart();
void myorder();

string Acurrentusers[500];
string Aorders[500];
int Aordernumbers[500];
float Agrandtotals[500];
float Aprices[500]={500,300};
int Aitemquantity[500]={3,5};
string Aitems[500];
string Ausername[500]={"dan","hell"};
string Apassword[500]={"dan","1234"};
string Arole[500]={"admin","user"};
string Acartitems[500];
float Acartprices[500];


string password();
string username();
string role();

void signup(string user, string pass, string role);
string signin(string user, string pass);
bool checkusername(string user);
bool checkcartitem(string item);
string getfield(string line, int field);
void load();
void loaditems();
string lower(string word);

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
{   string choice;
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
            cout << "username already exist\nsign up unsucceful";
            getch();

        }
        else{
            string pass = password();
            string userrole = role();
            signup(user, pass, userrole);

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
            cout<<"choose valid option";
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
    return user;
}
string role()
{
    string role;
    cout << "Enter your role (admin/user): ";
    
    while (true)
    {   cin >> role;
        role=lower(role);
        if (role=="admin" or role=="user")
        {
        return role;
        }
        else
        {
        cout<<"select from above roles:";
        getch();
        } 
    
    }
    
}

void signup(string user, string pass, string role)
{

    fstream f;
    f.open("credentials.txt",ios::app);
        Ausername[count] = user;
        Apassword[count] = pass;
        Arole[count] = role;
    f<<Ausername[count]<<","<<Apassword[count]<<","<<Arole[count]<<endl;
        count++;
        system("cls");
        cout << "successfuly signed up" << endl;
        getch();
    
}
string signin(string user, string pass)
{
    currentuser=user;
    for (int i = 0; i <= count; i++)
    {
        if (Ausername[i] ==  user and Apassword[i] == pass and Arole[i] == "admin")
        {
            cout << "welcome Admin";
            getch();
            return "admin";
        }
        else if (Ausername[i] == user and Apassword[i] == pass and Arole[i] == "user")
        {
            cout << "welcome user";
            getch();
            currentuser=user;
            return "user";
        }
    }

    cout << "sign in unsuccessful";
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
    cout << "enter choice:";
}
bool checkusername(string user)
{
    for (int i = 0; i <= count; i++)
    {
        if (user == Ausername[i])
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
    {   system("cls");
        setColor(11);
        admin();
        adminmenu();
        setColor(15);
        cout << "your choice:";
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
            showitems();
            cout<<"press any button for admin-menu";
            getch();
            system("cls");
        }
        else if (choice2 == 4)
        {   system("cls");
            deleteitems();
        }
        else if(choice2==5)
        {   system("cls");
            orders();
        }
        else if(choice2==7)
        {
            break;
        }
         else if(choice2==6)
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
    cout << "6. Chat with Users"<<endl;
    cout << "7. Log Out"<<endl;
    setColor(15);
}

void additems()
{
    string item;
    float price;
    
    while (true)
    {   system("cls");
        showitems();
        cout << "add item or enter c for admin-menu: ";
        getline(cin, item);
        item = lower(item);
        if (item == "c")
        {
            break;
        }
        bool exist=false;
        for(int i=0;i<itemcount;i++)
        {
            if(Aitems[i]==item){ exist=true; break; }
        }
        if(exist){cout<<"item already exist";getch();}
        else{
            cout<< "set item-price:";
        cin >> price;
        cin.ignore();

        Aitems[itemcount] = item;
        Aprices[itemcount] = price;
        fstream f;
        f.open("items&prices.txt",ios::app);
        f<<item<<","<<price<<endl;
        f.close();
        

        itemcount++;
        } 
    }
}

void showitems()
{   setColor(14);
    cout<<left<<setw(25)<<"item-name"<<setw(20)<<"item-price"<<endl;
    setColor(11);
    cout<<"_________________________________________________________"<<endl<<endl;
    for (int i = 0; i < itemcount; i++)
    {   
        if(  Aitems[i]=="removed" )
        {
            continue;
        }
        cout <<left<<setw(25)<<Aitems[i]<<setw(20)<<Aprices[i]<<endl;
        
    }
    cout<<"_________________________________________________________"<<endl;
}

void changeprice()
    {   string item;
        float newprice;

        system("cls");
    while (true)
    {      system("cls");
        showitems();
        cout<<"Enter item-name to reprice or c to for admin-menu:";
    getline(cin,item);
        item=lower(item);
        if(item=="c"){break;}
    for(int i=0;i<itemcount;i++)
    {
        if(item==lower(Aitems[i]))
        {
            cout<<"previous price:"<<Aprices[i]<<endl;
            cout<<"enter new price:";
            cin>>newprice;
            cin.ignore();
            Aprices[i]=newprice;
            cout<<"price updated successfully"<<endl;
            getch();
             fstream f;
        f.open("items&prices.txt",ios::out);
        
            for (int i = 0; i < itemcount; i++)
            {   if(Aitems[i]=="removed"){continue;}
                f<<Aitems[i]<<","<<Aprices[i]<<endl;
                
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
    {   system("cls");
        showitems();
          cout<<"Enter item-name to delete or c to for admin-menu:";
        getline(cin,item);
        item=lower(item);
        if(item=="c"){break;}
    for(int i=0;i<=itemcount;i++)
    {
        if(item==lower(Aitems[i]))
        {
            Aitems[i]="removed";
            Aprices[i]=0;
            cout<<"removed successfully"<<endl;
            getch();
        }
        fstream f;
        f.open("items&prices.txt",ios::out);
        
            for (int i = 0; i < itemcount; i++)
            {   if(Aitems[i]=="removed"){continue;}
                f<<Aitems[i]<<","<<Aprices[i]<<endl;
                
            }
            
        
    }
    } 
    }

    void userinterface()
    {   int choice;
        while(true)
        {   system("cls");
            setColor(11);
            user();
            usermenu();
            setColor(15);
            cout<<"your choice:";
            cin>>choice;
            cin.ignore();
            setColor(15);
            if(choice==1)
            {
                 addtocart();
            }
            else if(choice==2)
            {
                removefromcart();
            }
             else if(choice==3)
            {   
                placeorder();
            }
             else if(choice==5)
            {  
                myorder();
            }
            else if(choice==4)
            {
                userchat();
            }
              else if(choice==6)
            {  
                break;
            }
            else
            {
                cout<<"select from above options";
            }
        }
    }
    void usermenu()
    {
        setColor(14);
        cout<<"1.Add to Cart"<<endl;
        cout<<"2.Remove from Cart"<<endl;
        cout<<"3.Place Order"<<endl;
        cout<<"4.Chat with Admin"<<endl;
        cout<<"5.My Orders"<<endl;
        cout<<"6.Log Out"<<endl;
        setColor(15);
    }
    void addtocart()
    {   string item;
        int quantity;
        setColor(11);
        showitems();
        while (true)
        {
        setColor(14);
        cout<<"add you item or enter c to escape:";
        getline(cin,item);
        item=lower(item);
        if(item=="c"){break;}
        if(checkcartitem(item))
        {
        cout<<"item quantity:";
        cin>>quantity;
        cin.ignore();
 
        Acartitems[cartitemcount]=item;
        Aitemquantity[cartitemcount]=quantity;
        Acartprices[cartitemcount]=0;
        for(int i=0;i<itemcount;i++)
        {
            if(lower(Aitems[i])==item)
            {
                Acartprices[cartitemcount]=Aprices[i];
                break;
            }
        }
        cartitemcount++;
        cout<<"succefully added"<<endl;
        getch();
        }
        else
        {
            cout<<"currently not available";
            getch();
            cout<<endl;
        }
       
        }
        
        

        
    }
    void placeorder()
    {   string summary="";
        float grandtotal=0;
        string choice;
        itemsincart(); 
        cout<<endl<<endl;
        cout<<"do you want to confirm order[y/n]:";
        getline(cin,choice);
        choice=lower(choice);
        if(choice=="n" or choice=="no"){getch();}
        else if(choice=="y" or choice=="yes"){ 
        
for (int i = 0; i < cartitemcount; i++)
    {   
        
         if (Acartitems[i]=="removed")
    {
        continue;
    }
    
        summary+=Acartitems[i]+ "x"+to_string(Aitemquantity[i])+"|"+(to_string(Acartprices[i]*Aitemquantity[i]))+"\n";
         grandtotal+=Acartprices[i]*Aitemquantity[i];
       
    }
   
    int userordernumber = 1;
    for(int i = 0; i < ordercount; i++)
    {
        if(Acurrentusers[i] == currentuser)
        {
            userordernumber++;
        }
    }

    Acurrentusers[ordercount]=currentuser;
    Aordernumbers[ordercount]=userordernumber;
    Agrandtotals[ordercount]=grandtotal;
    Aorders[ordercount]=summary;
    for(int i=0;i<cartitemcount;i++)
    {
        Acartitems[i]="";
        Acartprices[i]=0;
        Aitemquantity[i]=0;
    }
    cartitemcount=0;
   
    cout<<"order placed succesfully"<<endl;
     fstream f;
    f.open(currentuser+"order.txt",ios::app);
    f<<"_________"<<endl;
    f<<"ORDER "<<Aordernumbers[ordercount]<<endl;
    f<<"_________"<<endl;
    f<<Aorders[ordercount]<<endl;
    f<<"Grand Total:"<<Agrandtotals[ordercount]<<endl;
    f<<"_____________________________________________"<<endl;
    f.close();
     ordercount++;
    getch();
}
else{

    getch();}
}

void removefromcart()
{
      string item;
        
    while (true)
    {       system("cls");
        itemsincart();
          cout<<"Enter item-name to delete or c to for admin-menu:";
        getline(cin,item);
        item=lower(item);
        if(item=="c"){break;}
    for(int i=0;i<=cartitemcount;i++)
    {
        if(item==lower(Acartitems[i]))
        {
            Acartitems[i]="removed";
            Acartprices[i]=0;
            cout<<"removed successfully"<<endl;
            getch();
        }
    }
    } 
}

bool checkcartitem(string item)
{
    item=lower(item);
    for(int i=0;i<=itemcount;i++)
    {
        if(lower(Aitems[i])==item)
        {
            return true;
        }
    }
    return false;
}
void orders()
{   fstream f;
    f.open("orders.txt",ios::app);
    for(int i=0;i<ordercount;i++)
    {   
     
        f<<"ORDER"<<endl;
        f<<"_______"<<endl;
        f<<"username: "<<Acurrentusers[i]<<endl;
        f<<"_______"<<endl;
        f<<Aorders[i]<<endl;
        f<<"Grand Total:"<<Agrandtotals[i]<<endl;
        f<<"_____________________________________________________________________________"<<endl<<endl;
    }
    f.close();
    string orders;
    f.open("orders.txt",ios::in);
    while (getline(f,orders))
    {
        cout<<orders<<endl;
    }
    f.close();
    getch();
}

void itemsincart()
{
    float grandtotal=0;
             setColor(14);
             cout<<left<<setw(25)<<"item-name"<<setw(20)<<"item-price"<<setw(20)<<"item-quantity"<<setw(20)<<"total"<<endl;
    setColor(11);
    cout<<"______________________________________________________________________________________________________________________"<<endl<<endl;
    for (int i = 0; i < cartitemcount; i++)
    {  
         if (Acartitems[i]=="removed")
    {
        continue;
    }
    
        cout <<left<<setw(25)<<Acartitems[i]<<setw(20)<<Acartprices[i]<<setw(20)<<Aitemquantity[i]<<setw(20)<<Acartprices[i]*Aitemquantity[i]<<endl;
        grandtotal+=Acartprices[i]*Aitemquantity[i];
    }
    cout<<"_______________________________________________________________________________________________________________________"<<endl;
cout << "GRAND TOTAL:"<<grandtotal<<endl;
}

void load()
{       fstream f;
        string line;
     f.open("credentials.txt",ios::in);
    while(getline(f,line))
    {       
        Ausername[count]=getfield(line,1);
        Apassword[count]=getfield(line,2);
        Arole[count]=getfield(line,3);
        count++;
        
    }
    
    f.close();
}
string getfield(string line, int field)
{
    string result;
    int countcomma=0;
     for(int j=0;j<line.length();j++)
            {
                if(line[j]==',')
                {
                    countcomma++;
                }
                else if(countcomma==field-1)
                {
                    result+=line[j];
                }
                
            }
            return result;
}

string lower(string word)
{   string result="";
    for(char ch:word)
    {
        if(ch>=65 and ch<=90){ch+=32;}
        result+=ch;
    }
    return result;

}
int userchat()
{   string userchat;
    string line;
    fstream f;
   while (true)
   {
    system("cls");
    setColor(11);
    cout<<"CHAT PORTAL"<<endl;
    setColor(14);
    cout<<"___________________"<<endl;
    setColor(11);
    cout<<"(type ""exit"" to return to menu)"<<endl;
    f.open(currentuser+"chat.txt",ios::in);
    setColor(14);
    while (getline(f,line))
    {
        cout<<line<<endl;
    }
    f.close();
    
    
    setColor(14);
    cout<<currentuser<<" : ";
    setColor(15);
    getline(cin,userchat);

    if(userchat=="exit"){return 0;}
    f.open(currentuser+"chat.txt",ios::app);
    f<<currentuser<<" : "<<userchat<<endl;
   f.close();
   }
   
    
}
int adminchat()
{   system("cls");
    string adminchat;
    string line;
    int usernum=1;
    string username;
    fstream f;
    for (int i = 0; i < count; i++)
    {   if(Arole[i]=="user")
        {
            cout<<usernum<<"."<<Ausername[i]<<endl;
            usernum++;
        }
        
    }
    cout<<"chat with: ";
    getline(cin,username);
    
    if(checkusername(username))
    {
         while(true)
         {
    system("cls");
    setColor(11);
    cout<<"CHAT PORTAL"<<endl;
    setColor(14);
    cout<<"___________________"<<endl;
    setColor(11);
    cout<<"(type ""exit"" to return to menu)"<<endl;
    f.open(username+"chat.txt",ios::in);
    setColor(11);
    while (getline(f,line))
    {
        cout<<line<<endl;
    }
    f.close();
    setColor(11);
    cout<<"Admin"<<" : ";
    setColor(15);
    getline(cin,adminchat);
    if(adminchat=="exit"){return 0;}
    f.open( username+"chat.txt",ios::app);
    f<<"Admin"<<" : "<<adminchat<<endl;
    f.close();
    }   
   
    }
    else
    {
    cout<<"user not found"<<endl;
    getch();
    }

   
   }
void loaditems()
{   
        string line;
        fstream f;
        f.open("items&prices.txt",ios::in);
        while (getline(f,line))
        {
            Aitems[itemcount]=getfield(line,1);
            Aprices[itemcount]=stof(getfield(line,2));
            itemcount++;
        }
        
         
    
    f.close();
}

void myorder()
{   string line;
    fstream f;
    system("cls");
    cout<<currentuser<<"'s all orders"<<endl<<"_________________________________________"<<endl<<endl;
    
    f.open(currentuser+"order.txt",ios::in);
    while (getline(f,line))
    {
        cout<<line<<endl;
    }
    setColor(15);
    cout<<"_________________________________________"<<endl;
    f.close();
    getch();
    
}

void setColor(int colorCode) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, colorCode);
}