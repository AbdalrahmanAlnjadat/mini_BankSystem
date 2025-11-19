#pragma once
#include<iostream>
#include"Global.h"
#include"ClsScreen.h"
#include"clsUser.h"
#include"ClsMainScreen.h"
#include"ClsUtil.h"
using namespace std;
class ClsLoginScreen:protected clsScreen
{
private:
	static bool _Login() {
        bool LoginFaild = false;
        int trials = 3;
        string Username, Password;
        do
        {

            if (LoginFaild)
            {
                trials--;
                cout << "\ninvalaid UserName/Password" << endl;
                cout << "you have " << trials << " left" << endl;
            }

            if (trials == 0) {
                cout << "\n you're locked after 3 faild trials" << endl;
                return false;
            }
            cout << "Enter Username? ";
            cin >> Username;

            cout << "Enter Password? ";
            cin >> Password;
            //Password = clsUtil::_enCryptUserNamePassword(Password, 2);

            CurrentUser = clsUser::Find(Username, Password);

            LoginFaild = CurrentUser.IsEmpty();

        } while (LoginFaild);
        CurrentUser.RegisterLogIn();
        clsMainScreen::ShowMainMenue();
        return true;
	}

    
public:
    static bool ShowLoginScreen() {
        
            system("cls");
            _DrawScreenHeader("\t  Login Screen");
            return _Login();

    }

};

