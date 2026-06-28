#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;
int b;

void displayUserData() 
{
    ifstream readfile("UserBalance.bin", ios::binary);
    if (!readfile) 
    {
        cout << "Error opening file!" << endl;
        return;
    }

    char username[20] = {0};
    char password[20] = {0};
   char balance[20];

    cout << "Stored Users:" << endl;
    while (readfile.read((char*)&username, sizeof(username))) 
    {
        readfile.read((char*)&password, sizeof(password));

        readfile.read((char*)&balance, sizeof(balance));
         b =std::stoi(balance);

        cout << "Username: " << username << ", Password: " << password << ", Balance: " << balance << endl;
    }

    readfile.close();
}

int main() 
{
    displayUserData();
    return 0;
}
