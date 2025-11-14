#pragma once
#include<iostream>
#include<string >
#include"clsInputValidate.h"
#include"clsBankClient.h"
#include "ClsScreen.h"
using namespace std;

class ClsUpdateClientScreen:protected clsScreen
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
    static void ShowUpdateClientScreen()
    {
        if (!CheckAccessRights(clsUser::enPermissions::pUpdateClients)) {
            return;
        }
        _DrawScreenHeader("\tUpdate Client Screen");

        string AccountNumber = "";

        cout << "\nPlease Enter client Account Number: ";
        AccountNumber = clsInputValidate::ReadString();

        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nAccount number is not found, choose another one: ";
            AccountNumber = clsInputValidate::ReadString();
        }

        clsBankClient Client1 = clsBankClient::Find(AccountNumber);

        _PrintClient(Client1);

        cout << "\nAre you sure you want to update this client y/n? ";

        char Answer = 'n';
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y')
        {

            cout << "\n\nUpdate Client Info:";
            cout << "\n____________________\n";


           _ReadClientInfo(Client1);

            clsBankClient::enSaveResults SaveResult;

            SaveResult = Client1.Save();

            switch (SaveResult)
            {
            case  clsBankClient::enSaveResults::svSucceseded:
            {
                cout << "\nAccount Updated Successfully :-)\n";

                _PrintClient(Client1);
                break;
            }
            case clsBankClient::enSaveResults::svFaildEmptyObject:
            {
                cout << "\nError account was not saved because it's Empty";
                break;

            }

            }

        }

    }
};

