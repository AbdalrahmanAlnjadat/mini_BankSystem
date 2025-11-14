#pragma once
#include <iostream>
#include"ClsLoginScreen.h"
#include "clsDate.h"
using namespace std;
class ClsRegisterLoginsIntoFile
{
private:
    static string _ConverUserObjectToLine(clsUser User, string Seperator = "#//#")
    {

        string UserRecord = "";
      
        UserRecord += clsDate::DateToString(clsDate()) + Seperator;
        UserRecord += User.UserName + Seperator;
        UserRecord += User.Password + Seperator;
        UserRecord += to_string(User.Permissions);

        return UserRecord;

    }
    void _AddDataLineToFile(string  stDataLine)
    {
        fstream MyFile;
        MyFile.open("LoginRegister.txt", ios::out | ios::app);

        if (MyFile.is_open())
        {

            MyFile << stDataLine << endl;

            MyFile.close();
        }

    }
    void addLoginsToFile() {
        if (ClsLoginScreen::ShowLoginScreen()==true) {
            _AddDataLineToFile(_ConverUserObjectToLine(CurrentUser));
        }
        else {
            return;
        }
    }

};

