#include <iostream>
#include <string>
#include <windows.h>
#include <conio.h>

using namespace std;

#define Box_EntryP_X 40
#define Box_EntryP_Y 10
#define Space 32
#define H_D_Line        205     // ═
#define V_D_Line        186     // ║
#define Corner_R_Up     187     // ╗
#define Corner_L_Up     201     // ╔
#define Corner_R_Down   188     // ╝
#define Corner_L_Down   200     // ╚

void Goto_X_Y(int x, int y);
void DrawBox();
void ChangeTextClr(int color);
void HideCursor();
bool Login();

int main() {
     SetConsoleOutputCP(437);
    // شاشة تسجيل الدخول
    if (!Login()) {
        cout << "Access Denied!\n";
        return 0;
    }

    // عرض القائمة الرئيسية
    int pos = 1, ch;
    DrawBox();
    HideCursor();

    while (true) {
        Goto_X_Y(Box_EntryP_X + 2, Box_EntryP_Y + 2);
        ChangeTextClr(pos == 1 ? 240 : 15);
        cout << " 1] Add new record ";

        Goto_X_Y(Box_EntryP_X + 2, Box_EntryP_Y + 3);
        ChangeTextClr(pos == 2 ? 240 : 15);
        cout << " 2] Update a new record ";

        Goto_X_Y(Box_EntryP_X + 2, Box_EntryP_Y + 4);
        ChangeTextClr(pos == 3 ? 240 : 15);
        cout << " 3] Delete an existing record ";

        Goto_X_Y(Box_EntryP_X + 2, Box_EntryP_Y + 5);
        ChangeTextClr(pos == 4 ? 240 : 15);
        cout << " 4] Exit ";

        ch = _getch();

        if (ch == -32 || ch == 224) {
            ch = _getch();
            if (ch == 72) { // Arrow Up
                pos--;
                if (pos < 1) pos = 4;
            } else if (ch == 80) { // Arrow Down
                pos++;
                if (pos > 4) pos = 1;
            }
        } else if (ch == 13) { // Enter key
            break;
        }
    }
    ChangeTextClr(15);
    return 0;
}

// شاشة تسجيل الدخول
bool Login() {
    string username, password;
    const string correctUsername = "m";
    const string correctPassword = "m";

    Goto_X_Y(50, 5);
    cout << "=== Login ===";

    Goto_X_Y(50, 7);
    cout << "Username: ";
    cin >> username;

    Goto_X_Y(50, 8);
    cout << "Password: ";
    cin >> password;

    if (username == correctUsername && password == correctPassword) {
        Goto_X_Y(50, 9);
        cout << "Login Successful!";
        Sleep(1000);
        return true;
    } else {
        Goto_X_Y(30, 10);
        cout << "Invalid credentials!";
        Sleep(1000);
        return false;
    }
}

void HideCursor() {
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    cursorInfo.dwSize = 1;
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(console, &cursorInfo);
}

void ChangeTextClr(int color) {
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(console, color);
}

void DrawBox() {
    int width = 36, height = 6;

    Goto_X_Y(Box_EntryP_X, Box_EntryP_Y);
    cout << (char)Corner_L_Up;
    for (int i = 0; i < width; i++) cout << (char)H_D_Line;
    cout << (char)Corner_R_Up;

    for (int i = 1; i <= height; i++) {
        Goto_X_Y(Box_EntryP_X, Box_EntryP_Y + i);
        cout << (char)V_D_Line;
        for (int j = 0; j < width; j++) cout << (char)Space;
        cout << (char)V_D_Line;
    }

    Goto_X_Y(Box_EntryP_X, Box_EntryP_Y + height + 1);
    cout << (char)Corner_L_Down;
    for (int i = 0; i < width; i++) cout << (char)H_D_Line;
    cout << (char)Corner_R_Down;
}

void Goto_X_Y(int x, int y) {
    COORD coord = {short(x), short(y)};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}
