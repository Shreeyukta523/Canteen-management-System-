#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

void displayUserData() 
{
    ifstream readfile("transaction.bin", ios::binary);
    if (!readfile) 
    {
        cout << "Error opening file!" << endl;
        return;
    }

    char fileusername[20] = {0};
    char syear[5] = {0}, smonth[5] = {0}, sdate[5] = {0};
    char b[100] = {0};
    
    cout << "Stored Transactions:" << endl;

    while (true) 
    {
        // Read the fixed-size fields
        readfile.read((char*)&syear, sizeof(syear));
        readfile.read((char*)&smonth, sizeof(smonth));
        readfile.read((char*)&sdate, sizeof(sdate));
        readfile.read((char*)&fileusername, sizeof(fileusername));
        readfile.read((char*)&b, sizeof(b));
        //Read qty
        int qty = 0;
        readfile.read((char*)&qty, sizeof(qty));
        //Read the amount
        int amount = 0;
        readfile.read((char*)&amount, sizeof(amount));

        // If any of these reads fail, break the loop
        if (readfile.gcount() == 0)
            break;

            cout << "Year: " << syear 
                 << " Month: " << smonth 
                 << " Date: " << sdate 
                 << " Username: " << fileusername 
                 << " Itemname: " << b 
                 << " Qty: " << qty 
                 << " Amount: " << amount << endl;

    }

    readfile.close();
}

int main() 
{
    displayUserData();
    return 0;
}
