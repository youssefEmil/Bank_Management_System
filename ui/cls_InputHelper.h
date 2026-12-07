#pragma once
#include <string>
#include <iostream>
#include <limits>
#ifdef _WIN32
    #include <conio.h>
#else
    #include <termios.h>
    #include <unistd.h>

    inline int _getch() {
        termios oldt{}, newt{};
        tcgetattr(STDIN_FILENO, &oldt);
        newt = oldt;
        newt.c_lflag &= ~(ICANON | ECHO);
        tcsetattr(STDIN_FILENO, TCSANOW, &newt);
        int ch = getchar();
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        return ch;
    }
#endif

using namespace std;

class cls_InputHelper {
public:
    static int ReadInt(const string& prompt = "  Enter ID: ") {
        int value = 0;
        cout << prompt;

        while (!(cin >> value)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\033[1;31m  Invalid number! Try again: \033[0m";
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return value;
    }

    static string ReadPasswordMasked(const string& prompt = "  Enter Password: ") {
        cout << prompt;
        string password = "";

        while (true) {
            int raw = _getch();

            if (raw == '\r' || raw == '\n') {
                cout << "\n";
                break;
            }
            else if (raw == '\b' || raw == 8) {
                if (!password.empty()) {
                    password.pop_back();
                    cout << "\b \b";
                }
            }
            else if (raw == 3) { // Ctrl+C
                password.clear();
                cout << "\n";
                break;
            }
            else if (raw == 0 || raw == 224) {
                // تجاهل مفاتيح الأسهم والوظائف الخاصة حتى لا تضيف رموزاً غريبة
                (void)_getch();
            }
            else if (raw >= 32 && raw <= 126) {
                char ch = static_cast<char>(raw);
                password.push_back(ch);
                cout << '*';
            }
        }

        return password;
    }
};