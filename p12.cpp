#include <iostream>
#include <graphics.h>
#include <conio.h>
#include <direct.h>
#include <vector>
#include <cstring>

using namespace std;

class Items {
public:
    char itemname[50];
    int price;
    int inventory;

    Items(const char name[50], int price, int inventory) {
        strcpy(this->itemname, name);
        this->price = price;
        this->inventory = inventory;
    }
};

vector<Items> item;

void all_items() {
    char b[50];
    int i = 0, a = 0;
    cout << "id" << "\t" << "itemname" << "\t\t\t\t\t" << "price" << "\t\t\t\t\t" << "inventory" << endl << endl;
    for (i = 0; i < item.size(); i++) {
        cout << i + 1 << "\t" << item[i].itemname << "\t\t\t\t\t" << item[i].price << "\t\t\t\t\t" << item[i].inventory << endl;
        // setcolor(WHITE);
        //setfillstyle(SOLID_FILL, RED);
    rectangle(58, 242 + a, 416, 287 + a);
        a = a + 70;
        
settextstyle(DEFAULT_FONT,0,25);
setbkcolor(0);
        outtextxy(78, 264 + a - 70, item[i].itemname);  // Adjust y-coordinate for proper placement
    }
}

void intro();
void loadimage(const char* image);

void loadimage(const char* image) {
    cleardevice();
    readimagefile(image, 0, 0, getmaxx(), getmaxy());
}

void secondpg() {
    const char* image = "p2.jpg";
    loadimage(image);
}

int main() {
    initwindow(1366, 768, (char*)"Khwopa Canteen");
    clearviewport();
    intro();

    item.push_back({"Fried Rice", 50, 10});
    item.push_back({"Chowmein", 50, 10});

    getch();
    secondpg();
    all_items();
    writeimagefile((char*)"hi.jpg", 0, 0, getmaxx(), getmaxy());
    getch();

    closegraph();
    return 0;
}

void intro() {
    const char* image = "firstpage.jpg";
    loadimage(image);
}


