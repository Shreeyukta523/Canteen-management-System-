#include <iostream>
#include <graphics.h>
#include <conio.h>
#include <direct.h>
#include <vector>
#include <cstring>
#include <fstream>
#include <cstdlib>
#include <set>


using namespace std;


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
void items_selection();
void finalarray();
void receipt_page();
void receipt();
void calculateAmount(int* amounts, string* quantities);

int selected_items[100], final_items[100], index = 0, no_ofitems = 0;
int m=0,t=0;
string* arr;
int* amounts;


// Class defination
class Items
{
public:
    char itemname[50];
    int price;
    int inventory;

    Items(const char name[50], int price, int inventory)
    {
        strcpy(this->itemname, name);
        this->price = price;
        this->inventory = inventory;
    }
};
vector<Items> item;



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


void loadimage(const char* image)
{
    cleardevice();
    readimagefile(image, 0, 0, getmaxx(), getmaxy());
}



void menupage()
{
    const char* image = "p2.jpg";
    loadimage(image);

    all_items();     // Calling all_items() function.

    while (true)
    {
        if (ismouseclick(WM_LBUTTONDOWN) || ismouseclick(WM_RBUTTONDOWN))
        {
            int x, y;
        if(ismouseclick(WM_LBUTTONDOWN))
           {
            getmouseclick(WM_LBUTTONDOWN, x, y);
            }
        if(ismouseclick(WM_RBUTTONDOWN))
           {
            getmouseclick(WM_RBUTTONDOWN, x, y);
            }
            if (x >= 535 && x <= 799 && y >= 681 && y <= 743)
            {
                LoginRegister_page();
                break;
            }
        }
    }
}


void LoginRegister_page()
{
    const char* image = "p3.jpg";
    loadimage(image);

    while (true)
    {
        if (ismouseclick(WM_LBUTTONDOWN) || ismouseclick(WM_RBUTTONDOWN))
        {
            int x, y;
            if(ismouseclick(WM_LBUTTONDOWN))
            {
            getmouseclick(WM_LBUTTONDOWN, x, y);
            }
            if(ismouseclick(WM_RBUTTONDOWN))
            {
            getmouseclick(WM_RBUTTONDOWN, x, y);
            }
            // Check if Back button is clicked
            if (x >= 10 && x <= 90 && y >= 371 && y <= 438)
            {
                menupage();
                break;
            }
            if (x >= 133 && x <= 458 && y >= 228 && y <= 286)
            {
                Registerpage();
                break;
            }
            else if (x >= 133 && x <= 458 && y >= 321 && y <= 378)
            {
                out_loginpage();
                break;
            }
            else if (x >= 133 && x <= 458 && y >= 413 && y <= 469)
            {
                loginpage();
                break;
            }
            else if (x >= 133 && x <= 458 && y >= 506 && y <= 562)
            {
                admin_loginpage();
                break;
            }
        }
    }
}


bool isUsernameUnique(const char* username)
{
    ifstream readfile("users.bin", ios::binary);
    char existingUsername[20] = {0};

    while (readfile.read((char*)&existingUsername, sizeof(existingUsername)))
    {
        if (strcmp(existingUsername, username) == 0)
        {
            readfile.close();
            return false;  // Username is not unique
        }
    }

    readfile.close();
    return true;  // Username is unique
}


void Registerpage()
{
    const char* image = "register.jpg";
    loadimage(image);

    registerUser();
}


// Function to handle user registration
void registerUser()
{
    char username[20] = {0}, password[20] = {0}, confirmPassword[20] = {0},balanceStr[20];;
    int balance = 0;
    int currentField = 0;  // Start with no field selected
    int previousField = 0; // To keep track of the previously selected field
    int mycolor = COLOR(207, 209, 210);

    while (true)
    {
        if (ismouseclick(WM_LBUTTONDOWN))
        {
            int x, y;
            getmouseclick(WM_LBUTTONDOWN, x, y);

            previousField = currentField; // Update previousField before changing currentField

            // Check if Back button is clicked
            if (x >= 10 && x <= 90 && y >= 371 && y <= 438)
            {
                LoginRegister_page();
                break;
            }

            // Check if the username field is clicked
            if (x >= 703 && x <= 1139 && y >= 234 && y <= 288)
            {
                currentField = 1;  // Username field selected
            }
            else if (x >= 703 && x <= 1139 && y >= 319 && y <= 372)
            {
                currentField = 2;  // Password field selected
            }
            else if (x >= 703 && x <= 1139 && y >= 403 && y <= 456)
            {
                currentField = 3;  // Confirm Password field selected
            }
            else if (x >= 788 && x <= 1051 && y >= 514 && y <= 578)
            {
                // Submit button clicked
                if (strlen(username) == 0 || strlen(password) == 0 || strlen(confirmPassword) == 0)
                {
                    const char* image = "regfillerror.jpg";
                    loadimage(image);
                    getch();
                    Registerpage();
                }
                else if (!isUsernameUnique(username))
                {
                    const char* image = "userexist.jpg";  // Display an error message indicating the username already exists
                    loadimage(image);
                    getch();
                    Registerpage();
                }
                else if (strcmp(password, confirmPassword) == 0)
                {
                    ofstream writefile("users.bin", ios::binary | ios::app);
                    writefile.write((char*)&username, sizeof(username));
                    writefile.write((char*)&password, sizeof(password));
                    writefile.close();

                    snprintf(balanceStr, sizeof(balanceStr), "%d", balance);

                    ofstream filewrite("UserBalance.bin", ios::binary | ios::app);
                    filewrite.write((char*)&username, sizeof(username));
                    filewrite.write((char*)&password, sizeof(password));
                    filewrite.write((char*)&balanceStr, sizeof(balanceStr));
                    filewrite.close();

                    const char* image = "regsuccess.jpg";
                    loadimage(image);
                    getch();

                    loginpage();
                }
                else
                {
                    const char* image = "pwunmatch.jpg";
                    loadimage(image);
                    getch();
                    Registerpage();
                }
                break;
            }

            // Clear the previous rectangle when a new field is selected
            if (previousField != 0 && previousField != currentField)
            {
                setcolor(mycolor);
                    if (previousField == 1)
                    {
                        rectangle(705, 236, 1136, 285);
                    }
                    else if (previousField == 2)
                    {
                        rectangle(705, 321, 1136, 369);
                    }
                    else if (previousField == 3)
                    {
                        rectangle(705, 405, 1136, 453);
                    }
            }
        }

        if (kbhit() && currentField != 0)
        {
            char ch = getch();
            if (ch == 13) // ENTER key
            {
                previousField = currentField;

                if (currentField == 1)
                {
                    currentField = 2;  // Move to password field
                }
                else if (currentField == 2)
                {
                    currentField = 3;  // Move to confirm password field
                }
                else if (currentField == 3)
                {
                    // Submit the form
                    if (strlen(username) == 0 || strlen(password) == 0 || strlen(confirmPassword) == 0)
                    {
                        const char* image = "regfillerror.jpg";
                        loadimage(image);
                        getch();
                        Registerpage();
                    }
                    else if (!isUsernameUnique(username))
                    {
                        const char* image = "userexist.jpg";  // Display an error message indicating the username already exists
                        loadimage(image);
                        getch();
                        Registerpage();
                    }
                    else if (strcmp(password, confirmPassword) == 0)
                    {
                        ofstream writefile("users.bin", ios::binary | ios::app);
                        writefile.write((char*)&username, sizeof(username));
                        writefile.write((char*)&password, sizeof(password));
                        writefile.close();

                        snprintf(balanceStr, sizeof(balanceStr), "%d", balance);

                        ofstream filewrite("UserBalance.bin", ios::binary | ios::app);
                        filewrite.write((char*)&username, sizeof(username));
                        filewrite.write((char*)&password, sizeof(password));
                        filewrite.write((char*)&balanceStr, sizeof(balanceStr));
                        filewrite.close();

                        const char* image = "regsuccess.jpg";
                        loadimage(image);
   
                        getch();

                        loginpage();
                    }
                    else
                    {
                        const char* image = "pwunmatch.jpg";
                        loadimage(image);
                        getch();
       
                        Registerpage();
                    }
                    break;
                }

                // Clear the previous rectangle when moving to the next field
                if (previousField != 0 && previousField != currentField)
                {
                    setcolor(mycolor);
                    if (previousField == 1)
                    {
                        rectangle(705, 236, 1136, 285);
                    }
                    else if (previousField == 2)
                    {
                        rectangle(705, 321, 1136, 369);
                    }
                    else if (previousField == 3)
                    {
                        rectangle(705, 405, 1136, 453);
                    }
                }
            }
            else if ( ch == 8 ) // Backspace to delete characters
            {
                if (currentField == 1 && strlen(username) > 0)
                {
                    username[strlen(username) - 1] = '\0';  // Remove last character
                    outtextxy(710, 247, (char*)"                                                     "); // Clear the text area
                    outtextxy(710, 247, username); // Redraw updated username
                }
                else if (currentField == 2 && strlen(password) > 0)
                {
                    password[strlen(password) - 1] = '\0';  // Remove last character
                    outtextxy(710, 335, (char*)"                                                     "); // Clear the text area
                    for (int i = 0; i < strlen(password); i++)
                    {
                        outtextxy(710 + i * 10, 335, (char*)"*"); // Redraw updated password
                    }
                }
                else if (currentField == 3 && strlen(confirmPassword) > 0)
                {
                    confirmPassword[strlen(confirmPassword) - 1] = '\0';  // Remove last character
                    outtextxy(710, 420, (char*)"                                                     "); // Clear the text area
                    for (int i = 0; i < strlen(confirmPassword); i++)
                    {
                        outtextxy(710 + i * 10, 420, (char*)"*"); // Redraw updated confirm password
                    }
                }
            }
            else
            {
                if (currentField == 1 && strlen(username) < 19)
                {
                    username[strlen(username)] = ch;
                }
                else if (currentField == 2 && strlen(password) < 19)
                {
                    password[strlen(password)] = ch;
                }
                else if (currentField == 3 && strlen(confirmPassword) < 19)
                {
                    confirmPassword[strlen(confirmPassword)] = ch;
                }

                // Update the display for each field
                setbkcolor(mycolor);
                setcolor(BLACK);
                outtextxy(710, 247, username);
                for (int i = 0; i < strlen(password); i++)
                {
                    outtextxy(710 + i * 10, 335, (char*)"*");
                }
                for (int i = 0; i < strlen(confirmPassword); i++)
                {
                    outtextxy(710 + i * 10, 420, (char*)"*");
                }
            }
        }

        // Draw the inside rectangle for the selected field
        if (currentField == 1)
        {
            setcolor(RED);
            rectangle(705, 236, 1136, 285);  // Slightly inside the username field
        }
        else if (currentField == 2)
        {
            setcolor(RED);
            rectangle(705, 321, 1136, 369);  // Slightly inside the password field
        }
        else if (currentField == 3)
        {
            setcolor(RED);
            rectangle(705, 405, 1136, 453);  // Slightly inside the confirm password field
        }
    }
}



void admin_loginpage()
{
    const char* image = "admin_login.jpg";
    loadimage(image);

    admin_login();
}


// Function to login into admin account
void admin_login()
{
    char username[20] = {0}, password[20] = {0};
    int currentField = 0;  // Start with no field selected
    int previousField = 0; // To keep track of the previously selected field
    int mycolor = COLOR(207, 209, 210);

    while (true)
    {
        if (ismouseclick(WM_LBUTTONDOWN))
        {
            int x, y;
            getmouseclick(WM_LBUTTONDOWN, x, y);

            previousField = currentField; // Update previousField before changing currentField

            // Check if Back button is clicked
            if (x >= 10 && x <= 90 && y >= 371 && y <= 438)
            {
                LoginRegister_page();
                break;
            }

            // Check if the username field is clicked
            if (x >= 679 && x <= 1115 && y >= 261 && y <= 314)
            {
                currentField = 1;  // Username field selected
            }
            else if (x >= 679 && x <= 1115 && y >= 365 && y <= 418)
            {
                currentField = 2;  // Password field selected
            }
            else if (x >= 789 && x <= 1053 && y >= 480 && y <= 542)
            {
                // Submit button clicked
                if (strlen(username) == 0 || strlen(password) == 0)
                {
                    const char* image = "adminfillerror.jpg";
                    loadimage(image);
                    getch();
                    admin_loginpage();
                }  
                else
                {
                    if (strcmp(username, "admin") == 0 && strcmp(password, "admin") == 0)
                    {
                        const char* image = "adminloginsuccess.jpg";
                        loadimage(image);
                        getch();
                        // Call the admin dashboard or main menu function here
                    }
                    else
                    {
                        const char* image = "adminnamepwerror.jpg";
                        loadimage(image);
                        getch();
                        admin_loginpage();
                    }
                }
                break;
            }

            // Clear the previous rectangle when a new field is selected
            if (previousField != 0 && previousField != currentField)
            {
                setcolor(mycolor);
                    if (previousField == 1)
                    {
                        rectangle(681, 263, 1112, 311);
                    }
                    else if (previousField == 2)
                    {
                        rectangle(685, 367, 1116, 415);
                    }
            }
        }

        if (kbhit() && currentField != 0)
        {
            char ch = getch();
            if (ch == 13) // ENTER key
            {
                previousField = currentField;

                if (currentField == 1)
                {
                    currentField = 2;  // Move to password field
                }
                else if (currentField == 2)
                {
                    // Submit the form
                    if (strlen(username) == 0 || strlen(password) == 0)
                    {
                        const char* image = "adminfillerror.jpg";
                        loadimage(image);
                        getch();
                        admin_loginpage();
                    }  
                    else
                    {
                        if (strcmp(username, "admin") == 0 && strcmp(password, "admin") == 0)
                        {
                            const char* image = "adminloginsuccess.jpg";
                            loadimage(image);
                            getch();
                            // Call the admin dashboard or main menu function here
                        }
                        else
                        {
                            const char* image = "adminnamepwerror.jpg";
                            loadimage(image);
                            getch();;
                            admin_loginpage();
                        }
                    }
                    break;
                }

                // Clear the previous rectangle when moving to the next field
                if (previousField != 0 && previousField != currentField)
                {
                    setcolor(mycolor);
                    if (previousField == 1)
                    {
                        rectangle(681, 263, 1112, 311);
                    }
                    else if (previousField == 2)
                    {
                        rectangle(685, 367, 1116, 415);
                    }
                }
            }
            else if ( ch == 8 ) // Backspace to delete characters
            {
                if (currentField == 1 && strlen(username) > 0)
                {
                    username[strlen(username) - 1] = '\0';  // Remove last character
                    outtextxy(686, 274, (char*)"                                                     "); // Clear the text area
                    outtextxy(686, 274, username); // Redraw updated username
                }
                else if (currentField == 2 && strlen(password) > 0)
                {
                    password[strlen(password) - 1] = '\0';  // Remove last character
                    outtextxy(686, 381, (char*)"                                                     "); // Clear the text area
                    for (int i = 0; i < strlen(password); i++)
                    {
                        outtextxy(686 + i * 10, 381, (char*)"*"); // Redraw updated password
                    }
                }
            }
            else
            {
                if (currentField == 1 && strlen(username) < 19)
                {
                    username[strlen(username)] = ch;
                }
                else if (currentField == 2 && strlen(password) < 19)
                {
                    password[strlen(password)] = ch;
                }

                // Update the display for each field
                setbkcolor(mycolor);
                setcolor(BLACK);
                outtextxy(686, 274, username);
                for (int i = 0; i < strlen(password); i++)
                {
                    outtextxy(686 + i * 10, 381, (char*)"*");
                }
            }
        }

        // Draw the inside rectangle for the selected field
        if (currentField == 1)
        {
            setcolor(RED);
            rectangle(681, 263, 1112, 311);  // Slightly inside the username field
        }
        else if (currentField == 2)
        {
            setcolor(RED);
            rectangle(685, 367, 1116, 415);  // Slightly inside the password field
        }
    }
}



void out_loginpage()
{
    const char* image = "outlogin.jpg";
    loadimage(image);

    outlogin();
}


// Function to login into admin account
void outlogin()
{
    char username[20] = {0};
    int currentField = 0;  // Start with no field selected
    int previousField = 0; // To keep track of the previously selected field
    int mycolor = COLOR(207, 209, 210);

    while (true)
    {
        if (ismouseclick(WM_LBUTTONDOWN))
        {
            int x, y;
            getmouseclick(WM_LBUTTONDOWN, x, y);

            previousField = currentField; // Update previousField before changing currentField

            // Check if Back button is clicked
            if (x >= 10 && x <= 90 && y >= 371 && y <= 438)
            {
                LoginRegister_page();
                break;
            }

            // Check if the username field is clicked
            if (x >= 671 && x <= 1107 && y >= 303 && y <= 357)
            {
                currentField = 1;  // Username field selected
            }
            else if (x >= 789 && x <= 1053 && y >= 480 && y <= 542)
            {
                // Submit button clicked
                if (strlen(username) == 0)
                {
                    const char* image = "outfillerror.jpg"; // Error message display
                    loadimage(image);
                    getch();
                    out_loginpage();
                }
                else
                {
                    ofstream writefile("outsiders.bin", ios::binary | ios::app); // Write to file
                    writefile.write((char*)&username, sizeof(username)); // Missing semicolon fixed here
                    
                    writefile.close();
                    const char* image = "outsuccess.jpg";
                    loadimage(image);
                    getch();
                    items_selection();
                }
                break;
            }
        }

        // Clear the previous rectangle when a new field is selected
        if (previousField != 0 && previousField != currentField)
        {
            setcolor(mycolor);
            if (previousField == 1)
            {
                rectangle(671, 303, 1107,357);
            }
        }

        if (kbhit() && currentField != 0)
        {
            char ch = getch();
            if (ch == 13) // ENTER key
            {
                if (strlen(username) == 0)
                {
                    const char* image = "outfillerror.jpg"; // Error message display
                    loadimage(image);
                    getch();
                    out_loginpage();
                }
                else
                {
                    ofstream writefile("outsiders.bin", ios::binary | ios::app); // Write to file
                    writefile.write((char*)&username, sizeof(username)); // Missing semicolon fixed here
                    writefile.close();
                    const char* image = "outsuccess.jpg";
                    loadimage(image);
                    getch();
                    items_selection();
                }
                break;
            }
            else if ( ch == 8 ) // Backspace to delete characters
            {
                if (currentField == 1 && strlen(username) > 0)
                {
                    username[strlen(username) - 1] = '\0';  // Remove last character
                    outtextxy(671+7, 303+13, (char*)"                                                     "); // Clear the text area
                    outtextxy(671+7, 303+13, username); // Redraw updated username
                }
            }
            else
            {
                if (currentField == 1 && strlen(username) < 19)
                {
                    username[strlen(username)] = ch;
                }

                // Update the display for each field
                setbkcolor(mycolor);
                setcolor(BLACK);
                outtextxy(671+7, 303+13, username);
            }
        }

        // Draw the inside rectangle for the selected field
        if (currentField == 1)
        {
            setcolor(RED);
            rectangle(671, 303, 1107,357);  // Slightly inside the username field
        }
    }
}


//check psw and username
bool isUserExist(const char* username,const char* password)
{
    ifstream readfile("users.bin", ios::binary);
    char existingUsername[20] = {0};
    char existingPassword[20] = {0};

    while ((readfile.read((char*)&existingUsername, sizeof(existingUsername))) && (readfile.read((char*)&existingPassword, sizeof(existingPassword))))
    {
        if ((strcmp(existingUsername, username) == 0) && ((strcmp(existingPassword, password) == 0)))
        {
            readfile.close();
            return true;  // Username is not unique
        }
    }

    readfile.close();
    return false;  // Username is unique
}



//loginpage
void loginpage()
{
    const char* image = "cuslogin.jpg";
    loadimage(image);

    loginUser();
}



// Function to handle user registration
void loginUser()
{
    char username[20] = {0}, password[20] = {0};
    int currentField = 0;  // Start with no field selected
    int previousField = 0; // To keep track of the previously selected field
    int mycolor = COLOR(207, 209, 210);

    while (true)
    {
        if (ismouseclick(WM_LBUTTONDOWN))
        {
            int x, y;
            getmouseclick(WM_LBUTTONDOWN, x, y);

            previousField = currentField; // Update previousField before changing currentField

            // Check if Back button is clicked
            if (x >= 10 && x <= 90 && y >= 371 && y <= 438)
            {
                LoginRegister_page();
                break;
            }

            // Check if the username field is clicked
            if (x >= 703 && x <= 1139 && y >= 234 && y <= 288)
            {
                currentField = 1;  // Username field selected
            }
            else if (x >= 703 && x <= 1139 && y >=319 && y <= 371)
            {
                currentField = 2;  // Password field selected
            }
           
            else if (x >= 789 && x <= 1053 && y >= 480 && y <= 542)
            {
                 if (strlen(username) == 0 || strlen(password) == 0 )
                {
                    const char* image = "cusfillerror.jpg";
                    loadimage(image);
                    getch();
                    loginpage();
                }
                else if (isUserExist(username,password))
                {
                    const char* image = "cusloginsuccess.jpg";  // success message indicating the username already exists
                    loadimage(image);
                    getch();
                    items_selection();
                    //order page
                }
                else if (!isUserExist(username,password))
                {
                    const char* image = "cusfail.jpg";  // Display an error message indicating the username already exists
                    loadimage(image);
                    getch();
                    loginpage();
                }
                break;
            }

            // Clear the previous rectangle when a new field is selected
            if (previousField != 0 && previousField != currentField)
            {
                setcolor(mycolor);
                    if (previousField == 1)
                    {
                        rectangle(703, 234, 1139, 288);
                    }
                    else if (previousField == 2)
                    {
                        rectangle(703, 319, 1139, 371);
                    }                 
            }
        }

        if (kbhit() && currentField != 0)
        {
            char ch = getch();
            if (ch == 13) // ENTER key
            {
                previousField = currentField;

                if (currentField == 1)
                {
                    currentField = 2;  // Move to password field
                }
                else if (currentField == 2)
                {
                    // Submit the form
                   if (strlen(username) == 0 || strlen(password) == 0 )
                {
                    const char* image = "cusfillerror.jpg";
                    loadimage(image);
                    getch();
                    loginpage();
                }
                else if (isUserExist(username,password))
                {
                    const char* image = "cusloginsuccess.jpg";  // success message indicating the username already exists
                    loadimage(image);
                    getch();
                    items_selection();
                    //order page
                }
                else if (!isUserExist(username,password))
                {
                    const char* image = "cusfail.jpg";  // Display an error message indicating the username already exists
                    loadimage(image);
                    getch();
                    loginpage();
                }
   
                    break;
                }

                // Clear the previous rectangle when moving to the next field
                if (previousField != 0 && previousField != currentField)
                {
                    setcolor(mycolor);
                    if (previousField == 1)
                    {
                        rectangle(703, 234, 1139, 288);
                    }
                    else if (previousField == 2)
                    {
                        rectangle(703, 319, 1139, 371);
                    }
                   
                }
            }
            else if ( ch == 8 ) // Backspace to delete characters
            {
                if (currentField == 1 && strlen(username) > 0)
                {
                    username[strlen(username) - 1] = '\0';  // Remove last character
                    outtextxy(703+7, 234+13, (char*)"                                                     "); // Clear the text area
                    outtextxy(703+7, 234+13, username); // Redraw updated username
                }
                else if (currentField == 2 && strlen(password) > 0)
                {
                    password[strlen(password) - 1] = '\0';  // Remove last character
                    outtextxy(703+7, 319+13, (char*)"                                                     "); // Clear the text area
                    for (int i = 0; i < strlen(password); i++)
                    {
                        outtextxy(703+7 + i * 10, 319+13, (char*)"*"); // Redraw updated password
                    }
                }
               
               
            }
            else
            {
                if (currentField == 1 && strlen(username) < 19)
                {
                    username[strlen(username)] = ch;
                }
                else if (currentField == 2 && strlen(password) < 19)
                {
                    password[strlen(password)] = ch;
                }
               
                // Update the display for each field
                setbkcolor(mycolor);
                setcolor(BLACK);
                outtextxy(703+7, 234+13, username);
                for (int i = 0; i < strlen(password); i++)
                {
                    outtextxy(703+7 + i * 10, 319+13, (char*)"*"); // Redraw updated password
                }
               
            }
        }

        // Draw the inside rectangle for the selected field
        if (currentField == 1)
        {
            setcolor(RED);
            rectangle(703, 234, 1139, 288);  // Slightly inside the username field
        }
        else if (currentField == 2)
        {
            setcolor(RED);
            rectangle(703, 319, 1139, 371);  // Slightly inside the password field
        }
       
    }
}

void items_selection()
{
    const char* image = "selectmenu.jpg";
    loadimage(image);

    // Order Menu
    all_items();

    while (true)
    {
        if (ismouseclick(WM_LBUTTONDOWN) || ismouseclick(WM_RBUTTONDOWN))
        {
            int x, y, a = 0;
            if(ismouseclick(WM_LBUTTONDOWN))
            {
            getmouseclick(WM_LBUTTONDOWN, x, y);
            }
            if(ismouseclick(WM_RBUTTONDOWN))
            {
            getmouseclick(WM_RBUTTONDOWN, x, y);
            }
            // Check if Back button is clicked
            if (x >= 274 && x <= 355 && y >= 43 && y <= 110)
            {   
                for (int i = 0; i < 100; i++) 
                {
                    selected_items[i] = 0;
                }
                LoginRegister_page();
                break;
            }

            for(int i=1; i <= item.size(); i++)
            {
                if (x >= 58 && x <= 416 && y >= 242 + a && y <= 287 + a)
                {
                    selected_items[index] = i;
                    index += 1;

                     // Draw a small tick mark enclosed in a green square at the top right corner
                    int square_size = 15;
                    int square_x = 416 - square_size - 5;
                    int square_y = 242 + a + 5;
                    
                    // Draw the green square boundary
                    setcolor(LIGHTGREEN);
                    rectangle(square_x, square_y, square_x + square_size, square_y + square_size);

                    // Draw the white tick mark inside the square
                    setcolor(WHITE);
                    line(square_x + 3, square_y + square_size / 2, square_x + square_size / 2, square_y + square_size - 3);
                    line(square_x + square_size / 2, square_y + square_size - 3, square_x + square_size - 3, square_y + 3);

                    break; // Ensure only one field is selected at a time
                }
                a = a + 70;
            }

            if (x >= 535 && x <= 799 && y >= 681 && y <= 743)
            {
                finalarray();
                receipt_page();
                break;
            }
        } 
    }

    getch();
}



void finalarray()
{
    for (int i=0; i<index; i++)
    {
        cout << selected_items[i] << " ";
    }
    cout << endl;

    

    int n = sizeof(selected_items) / sizeof(selected_items[0]);

    // set is used to remove duplicates
    set <int> uniqueSet(selected_items, selected_items + n);

    // Converts the set back to a vector (or array)
    vector <int> uniqueVec(uniqueSet.begin(), uniqueSet.end());

    // Output the unique values
    int i = 0;
    for (int value : uniqueVec) 
    {
        cout << value << " ";
        final_items[i] = value;
        i++;
    }
    cout << endl;
    no_ofitems = i-1;
    
    for(int j = 1; j <i; j++)
    {
        cout << final_items[j] << " ";
    }

}



void receipt_page()
{
    const char* image = "receiptpage.jpg";
    loadimage(image);

    receipt();
    getch();
}



/*void calculateAmount(int* amounts, string* quantities)//pointers that takes pre-declared pointers
{char b[100],c[100],d[100];
int count=0;
cout<<"ready\n";
 for (int i = 0; i < no_ofitems; i++)
    {
        int qty = atoi(quantities[i].c_str()); // Convert quantity string to integer
        amounts[i] = item[final_items[i + 1] - 1].price * qty; // Multiply price by quantity
    }


    for (int i = 0; i < no_ofitems; i++)

    { 
        int qty = atoi(quantities[i].c_str()); // Convert quantity string to integer
        if( item[final_items[i + 1] - 1].inventory<qty)
       {
        const char* image = "stocklimit.jpg";
    loadimage(image);
       strcpy(c,item[final_items[i + 1] - 1].itemname);
       setbkcolor(COLOR(252,243,231));
      outtextxy(824+15, 282+15, c);
      sprintf(b, "%d",  item[final_items[i + 1] - 1].inventory);
      strcpy(c,b);
      outtextxy(824+15, 375+15, c);
      count++;
      getch();}
      // Multiply price by quantity
    }
if(count>0)
{cout<<"\nhi";
    for (int i = 0; i <no_ofitems; i++) 
                {
                    amounts[i] = 0;
                }

    receipt_page();
    
    

}
    
}*/

void receipt()

{   
string* arr = new string[no_ofitems];
int* amounts = new int[no_ofitems]{0};if(no_ofitems<=0)
{
    while (true)
    {
        // Handle mouse clicks
        if (ismouseclick(WM_LBUTTONDOWN))
        {
            int x, y;
            getmouseclick(WM_LBUTTONDOWN, x, y);

            // Check if Back button is clicked
            if (x >= 0 && x <= 80 && y >= 343 && y <= 410)
            {
                for (int i = 0; i < 100; i++) 
                {
                    selected_items[i] = 0;
                }
                items_selection(); // Navigate back to the previous page
               
                 // Exit the while loop
            }
        }
}}
    int mycolor = COLOR(207, 209, 210);  // Default color for deselecting
    settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 2);
    int DARKCYANGREEN = COLOR(0, 100, 100);  // RGB values for a dark cyan green
    setbkcolor(DARKCYANGREEN);

    int r = 0;
    char b[50];
    
    // Draw all rectangles
    for (int i = 1, a = 0; i <= no_ofitems; i++, a += 68)
    {
        r = final_items[i];
setcolor(mycolor);
        rectangle(210, 229 + a, 464, 276 + a);
        rectangle(545, 229 + a, 654, 276 + a);
        rectangle(748, 229 + a, 857, 276 + a);  // QTY. Rectangle
        rectangle(928, 229 + a, 1178, 276 + a);  // AMOUNT Rectangle

        setcolor(mycolor);
        setfillstyle(SOLID_FILL, mycolor);
        bar(748, 229 + a, 857, 276 + a);
        setbkcolor(DARKCYANGREEN);

        sprintf(b, "%d", item[r-1].price);

        setcolor(WHITE);
        
        outtextxy(260, 240 + a , item[r-1].itemname);
        outtextxy(576, 240 + a, b);

        delay(20);
    }
    
    
    b[50] = {0};

    int currentBox = 0;
    int previousBox = 0;
    char qtyText[20] = {0};
     // Array to store calculated amounts
    
    while (true)
    {
        // Handle mouse clicks
        if (ismouseclick(WM_LBUTTONDOWN))
        {
            int x, y;
            getmouseclick(WM_LBUTTONDOWN, x, y);

            // Check if Back button is clicked
            if (x >= 0 && x <= 80 && y >= 343 && y <= 410)
            {
                for (int i = 0; i < 100; i++) 
                {
                    selected_items[i] = 0;
                }
                items_selection(); // Navigate back to the previous page
                delete[] arr;
                delete[] amounts;
                return; // Exit the while loop
            }

            // Check if TOTAL AMOUNT button is clicked
            if (x >= 387 && x <= 647 && y >= 691 && y <= 753) 
            {
                // Before exiting, store the current qtyText into arr[currentBox -1] if currentBox != 0
                if (currentBox != 0)
                {
                    arr[currentBox -1] = qtyText;
                }

                // Calculate the total amounts
                cout<<"move";
              
                char b[100],c[100],d[100];
int count=0;
cout<<"ready\n";
 for (int i = 0; i < no_ofitems; i++)
    {
        int qty = atoi(arr[i].c_str()); // Convert quantity string to integer
        amounts[i] = item[final_items[i + 1] - 1].price * qty; // Multiply price by quantity
    }


    for (int i = 0; i < no_ofitems; i++)

    { 
        int qty = atoi(arr[i].c_str()); // Convert quantity string to integer
        if( item[final_items[i + 1] - 1].inventory<qty)
       {
        const char* image = "stocklimit.jpg";
    loadimage(image);
       strcpy(c,item[final_items[i + 1] - 1].itemname);
       setbkcolor(COLOR(252,243,231));
      outtextxy(824+15, 282+15, c);
      sprintf(b, "%d",  item[final_items[i + 1] - 1].inventory);
      strcpy(c,b);
      outtextxy(824+15, 375+15, c);
      count++;
      getch();}
      // Multiply price by quantity
    }
if(count>0)
{cout<<"\nhi";
    for (int i = 0; i <no_ofitems; i++) 
                {
                    amounts[i] = 0;
                }

    receipt_page();
    cout<<"next";


}

 
 for(int i = 1; i <= no_ofitems; i++)
 {cout<<"\n"<<amounts[i-1]<<"\n";}

      
               int a=0;
                // Display the calculated amounts in the AMOUNT rectangles
                for (int i = 1; i <= no_ofitems; i++)
                {
                    setcolor(WHITE);
                    setfillstyle(SOLID_FILL, DARKCYANGREEN);
                    bar(929, 230 + a, 1177, 275 + a); 
                    //cout<<"\n"<<amounts[i-1]<<"\n";// Clear previous content in the AMOUNT rectangles
                    sprintf(b, "%d", amounts[i - 1]);
                    cout<<b;
                    setbkcolor(DARKCYANGREEN);
                    outtextxy(440, 240 + a, b); // Display the calculated amount
                     a += 68;
                }
       // Calculate the sum of all amounts
                int totalAmount = 0;
                for (int k = 0; k < no_ofitems; k++)
                {
                    totalAmount += amounts[k];
                }

          
                
                // Display the total amount in the specified field
                setcolor(WHITE);
                setfillstyle(SOLID_FILL, COLOR(14, 168, 145));
                bar(1058, 618, 1220, 664); // Clear previous content in the total amount rectangle
                sprintf(b, "%d", totalAmount);
                setbkcolor(COLOR(14, 168, 145));
                outtextxy(1060, 629, b); // Display the total amount
                getch();
         
                break;
                
                

            }
            
int a=0;
            // Check if any quantity box is clicked
            for (int i = 1; i <= no_ofitems; i++)
            {
                if (x >= 748 && x <= 857 && y >= 229 + a && y <= 276 + a)
                {
                    // Before switching, store the current qtyText into arr[currentBox -1] if currentBox != 0 and currentBox != i
                    if (currentBox != 0 && currentBox != i)
                    {
                        arr[currentBox -1] = qtyText;

                        // Clear the previous rectangle when a new box is selected
                        setcolor(mycolor);
                        rectangle(748, 229 + (currentBox - 1) * 68, 857, 276 + (currentBox - 1) * 68);

                        // Clear and re-display the stored qtyText
                        setfillstyle(SOLID_FILL, mycolor);
                        bar(749, 230 + (currentBox -1) * 68, 856, 275 + (currentBox -1) * 68);
                        setbkcolor(mycolor);
                        setcolor(BLACK);
                        strcpy(b, arr[currentBox -1].c_str());
                        outtextxy(758, 240 + (currentBox -1) * 68,b);
                    }

                    // Set currentBox to the newly clicked box
                    currentBox = i;

                    // Load any previously stored quantity into qtyText
                    strncpy(qtyText, arr[currentBox -1].c_str(), sizeof(qtyText) -1);
                    qtyText[sizeof(qtyText) -1] = '\0'; // Ensure null-termination

                    // Highlight the selected rectangle
                    setcolor(RED);
                    rectangle(748, 229 + a, 857, 276 + a);

                    // Display the existing qtyText in the selected rectangle
                    setfillstyle(SOLID_FILL, mycolor);
                    bar(749, 230 + a, 856, 275 + a);
                    setbkcolor(mycolor);
                    setcolor(BLACK);
                    outtextxy(758, 240 + a, qtyText);

                    break;  // Exit the for loop
                }
                a += 68;
            }
        }

        // Detect Keyboard Hit
        if (kbhit() && currentBox != 0)
        {
            char ch = getch();

            if ( ch == 13 )  // ENTER key to move to the next box
            { cout<<"ho";
                arr[currentBox - 1] = qtyText;
                previousBox = currentBox;
              

                // Clear the highlight from the previous box
                setcolor(mycolor);
                rectangle(748, 229 + (previousBox -1) * 68, 857, 276 + (previousBox -1) * 68);

                // Clear and re-display the stored qtyText
                setfillstyle(SOLID_FILL, mycolor);
                bar(749, 230 + (previousBox -1) * 68, 856, 275 + (previousBox -1) * 68);
                setbkcolor(mycolor);
                setcolor(BLACK);
                strcpy(b, arr[previousBox -1].c_str());
                outtextxy(758, 240 + (previousBox -1) * 68,b);

                // Automatically move to the next box
                if (currentBox < no_ofitems)
                {
                    currentBox++;

                    // Load any previously stored quantity into qtyText
                    strncpy(qtyText, arr[currentBox - 1].c_str(), sizeof(qtyText) - 1);
                    qtyText[sizeof(qtyText) -1] = '\0'; // Ensure null-termination

                    // Highlight the new selected rectangle
                    setcolor(RED);
                    rectangle(748, 229 + (currentBox - 1) * 68, 857, 276 + (currentBox - 1) * 68);

                    // Display the existing qtyText in the selected rectangle
                    setfillstyle(SOLID_FILL, mycolor);
                    bar(749, 230 + (currentBox - 1) * 68, 856, 275 + (currentBox - 1) * 68);
                    setbkcolor(mycolor);
                    setcolor(BLACK);
                    outtextxy(758, 240 + (currentBox - 1) * 68, qtyText);
                }
                else
                {
                    // If at the last box, reset currentBox to zero
                    currentBox = 0;
                }
            }
            else if ( ch == 8 )  // BACKSPACE key to delete characters
            {
                int len = strlen(qtyText);
                if (len > 0)
                {
                    qtyText[len - 1] = '\0';

                    // Clear the rectangle and re-display the updated qtyText
                    setfillstyle(SOLID_FILL, mycolor);
                    bar(749, 230 + (currentBox - 1) * 68, 856, 275 + (currentBox - 1) * 68);
                    setbkcolor(mycolor);
                    setcolor(BLACK);
                    outtextxy(758, 240 + (currentBox - 1) * 68, qtyText);
                }
            }
            else if (isdigit(ch)) // Accept only numeric input for quantities
            {
                int len = strlen(qtyText);
                if (len < sizeof(qtyText) - 1)
                {
                    qtyText[len] = ch;
                    qtyText[len + 1] = '\0';

                    // Clear the rectangle and re-display the updated qtyText
                    setfillstyle(SOLID_FILL, mycolor);
                    bar(749, 230 + (currentBox - 1) * 68, 856, 275 + (currentBox - 1) * 68);
                    setbkcolor(mycolor);
                    setcolor(BLACK);
                    outtextxy(758, 240 + (currentBox - 1) * 68, qtyText);
                }
            }
        }
    }

    delete[] arr;
    delete[] amounts;
}





int main()
{
    initwindow(1366, 768, (char*)"Khwopa Canteen");
    clearviewport();

    intro();
    getch();

    item.push_back({"Fried Rice", 50, 10});
    item.push_back({"Chowmein", 50, 10});
    item.push_back({"Chiya", 20, 10});
    item.push_back({"Veja Fry", 1000, 10});

    menupage();

    getch();

    closegraph();
    return 0;
}


void intro() 
{
    const char* image = "p1.jpg";
    loadimage(image);
}


