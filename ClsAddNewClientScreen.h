#pragma once
#include<iostream>
#include"ClsMainScreen.h"
#include"ClsScreen.h"
#include"clsBankClient.h"
using namespace std;
class ClsAddNewClientScreen:protected clsScreen
{
private:
	  static void _ReadClientInfo(clsBankClient& client) {
        cout << "enter First Name:" << endl;
        client.FirstName = clsInputValidate::ReadString();
        cout << "enter Last Name:" << endl;
        client.LastName = clsInputValidate::ReadString();
        cout << "enter Email:" << endl;
        client.Email = clsInputValidate::ReadString();
        cout << "Enter Phone:" << endl;
        client.Phone = clsInputValidate::ReadString();
        cout << "enter PinCode" << endl;
        client.PinCode = clsInputValidate::ReadString();
        cout << "enter Account Balance:" << endl;
        client.AccountBalance = clsInputValidate::ReadFloatNumber();

    }
      static void _PrintClient(clsBankClient client)
       {
           cout << "\nClient Card:";
           cout << "\n___________________";
           cout << "\nFirstName   : " << client.FirstName;
           cout << "\nLastName    : " << client.LastName;
           cout << "\nFull Name   : " << client.FullName();
           cout << "\nEmail       : " << client.Email;
           cout << "\nPhone       : " << client.Phone;
           cout << "\nAcc. Number : " << client.AccountNumber();
           cout << "\nPassword    : " << client.PinCode;
           cout << "\nBalance     : " << client.AccountBalance;
           cout << "\n___________________\n";

       }
public:
    static void ShowAddNewClientScreen()
    {
        if (!CheckAccessRights(clsUser::enPermissions::pAddNewClient)) {
            return;
        }

        _DrawScreenHeader("\t  Add New Client Screen");

        string AccountNumber = "";

        cout << "\nPlease Enter Account Number: ";
        AccountNumber = clsInputValidate::ReadString();
        while (clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nAccount Number Is Already Used, Choose another one: ";
            AccountNumber = clsInputValidate::ReadString();
        }

        clsBankClient NewClient = clsBankClient::GetAddNewClientObject(AccountNumber);


        _ReadClientInfo(NewClient);

        clsBankClient::enSaveResults SaveResult;

        SaveResult = NewClient.Save();

        switch (SaveResult)
        {
        case  clsBankClient::enSaveResults::svSucceseded:
        {
            cout << "\nAccount Addeded Successfully :-)\n";
            _PrintClient(NewClient);
            break;
        }
        case clsBankClient::enSaveResults::svFaildEmptyObject:
        {
            cout << "\nError account was not saved because it's Empty";
            break;

        }
        case clsBankClient::enSaveResults::SvFaildIsalreadyExist:
        {
            cout << "\nError account was not saved because account number is used!\n";
            break;

        }
        }
    }

};

