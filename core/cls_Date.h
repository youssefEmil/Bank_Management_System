#pragma once
#pragma warning(disable : 4996)
#include <string>
#include <ctime>

using namespace std;

class cls_Date {
public:
    static string GetSystemDateTimeString() {
        time_t t = time(0);
        tm* now = localtime(&t);

        short Day    = now->tm_mday;
        short Month  = now->tm_mon + 1;
        short Year   = now->tm_year + 1900;
        short Hour   = now->tm_hour;
        short Minute = now->tm_min;
        short Second = now->tm_sec;

        string Date = to_string(Day) + "/" + to_string(Month) + "/" + to_string(Year);
        string Time = to_string(Hour) + ":" + to_string(Minute) + ":" + to_string(Second);

        return Date + " - " + Time;
    }
};