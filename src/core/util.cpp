#include "util.h"
#include <cstring>
#include <cctype>
#include <iostream>
#include <iomanip>
using namespace std;

// Primitive helper utilities, clamping, and screen control


int clampInt(int val, int minVal, int maxVal)
{
    return (val>maxVal?maxVal:val<minVal?minVal:val);
}
void trimWhitespace(char* str)
{
    if (str==nullptr) return;
    int start=0,end=strlen(str)-1;
    while (start<=end&&(str[start]==' '||str[start]=='\n'||str[start]=='\t'||str[start]=='\r')) start++;
    while (end>=start&&(str[end]==' '||str[end]=='\n'||str[end]=='\t'||str[end]=='\r')) end--;
    int j=0;
    for (int i = start;i<=end;i++)  {str[j]=str[i];j++;}
    str[j]='\0';
}
bool stringEquals(const char* a, const char* b)
{
    bool rs=true;
    if ((a!=nullptr&&b!=nullptr)&&strlen(a)==strlen(b)) 
    {
        for (int i=0;i<int(strlen(a));i++)
        {
            if (a[i]!=b[i]) rs=false;
        }
    }
    else rs=false;
    return rs;
}
void printHeader(const char* title)
{
    cout << endl;
    cout << setfill('=') << setw(80) << "" << endl << setfill(' ') << setw(40-strlen(title)/2) << "";
    for (int i = 0;int(i<(int)strlen(title));i++)
    cout << (char)toupper(title[i]);
    cout << endl << setfill('=') << setw(80) << "" << endl;
}
void clearScreen()
{
    cout << "\033[2J\033[1;1H";
}
