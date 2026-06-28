
// Class defination
class Items
{
public:
    char itemname[50];
    int price;
    int inventory;

    Items() {}  // Default constructor

    Items(const char name[50], int price, int inventory)
    {
        strcpy(this->itemname, name);
        this->price = price;
        this->inventory = inventory;
    }
};
vector<Items> item;

class User 
{
    public:

    char username[20];
    char password[20];
    char balance[20];
 
};

class PinCode 
{
    public:

    char username[20];
    char pincode[5];

};



//Function Prototype
void loadimage(const char* image);
void intro();
void menupage();
void all_items();
void LoginRegister_page();
bool isUsernameUnique(const char* username);
bool isUserExist(const char* username, const char* password);
void Registerpage();
void registerUser();
void admin_loginpage();
void admin_login();
void out_loginpage();
void outlogin();
void loginUser();
void loginpage();
void items_selection(char username[20], char password[20]);
void finalarray();
void receipt_page(char username[20], char password[20]);
void receipt(char username[20], char password[20]);
void CheckStockLimit(int* amounts, string* quantities, char username[20], char password[20]);
int get_year();
int get_month();
int get_date();
void remainbalance(int rembalance, int totalamt, char username[20], char password[20]);
bool isOutExist(const char* username);
void payment_cus(char username[20], char password[20], int totalamt, int balance, int d);
void payment_out(char username[20], char password[20], int totalamt);
void resetpage();
bool pincheck(char username[20],char pincode[5]);
void cuslistpage();
void loadUserData(User users[], int &userCount, PinCode pincodes[], int &pinCount);
void displayUserData(User users[], int userCount, PinCode pincodes[], int pinCount);
void admin_das();
void transactionpage();
void allitempage();
void acccus(char username[20]);
bool searchUser(const char* username);
void loadconfirm(char username[20],char search[20],char pass[20]);
void deleteUser(const char username[20]);
void transaction_track(char syear[5], char smonth[5], char sdate[5], char fileusername[20], char b[100], int qty, int amount, int y);
void saveItemsToFile(const vector<Items>& items, const char* filename);
vector<Items> loadItemsFromFile(const char* filename);
void displayItemDetails(const Items& item);
void saveItemDetails(const Items& itemupdate, const char* originalItemName);
void deleteItem(const char* itemName);
bool searchItem(const char* searchText, Items& foundItem);
void editItemDetails(Items& item);
void appendItem(const Items& newItem);
void additem();



int selected_items[100], final_items[100], index = 0, no_ofitems = 0;
string* arr;
int* amounts;



int get_date()
{
    time_t t = time(0);   // get time now
    tm* now = localtime(&t);
    
    int date = now->tm_mday;
    
    cout << date << endl;


    return date;
}



int get_year()
{
    time_t t = time(0);   // get time now
    tm* now = localtime(&t);
    
    int year = now->tm_year + 1900;
    
    cout << year << endl;


    return year;
}



int get_month()
{
    time_t t = time(0);   // get time now
    tm* now = localtime(&t);
    
    int month = now->tm_mon + 1;
    
    cout << month << endl;


    return month;
}



void all_items()
{
    char b[50];
    int i = 0, a = 0;

    setcolor(WHITE);

    for (i = 0; i < item.size(); i++)
    {
        // Draw rectangles
        rectangle(58, 242 + a, 416, 287 + a);
        rectangle(491, 242 + a, 849, 287 + a);
        rectangle(905, 242 + a,1262, 287 + a);
        a = a + 70;
       
        // Set text style and background color
        settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 2);
        int DARKCYANGREEN = COLOR(0, 100, 100);  // RGB values for a dark cyan green
        setbkcolor(DARKCYANGREEN);

        // Convert price to string
        sprintf(b, "%d", item[i].price);

        // Display item name and price
        outtextxy(165, 264 + a - 80, item[i].itemname);
        outtextxy(630, 264 + a - 80, (char *)"Rs.");
        outtextxy(680, 264 + a - 80, b);
        sprintf(b, "%d", item[i].inventory);
        outtextxy(1060, 264 + a - 80, b);  // Adjust y-coordinate for proper placement

        delay(20);
    }
}

