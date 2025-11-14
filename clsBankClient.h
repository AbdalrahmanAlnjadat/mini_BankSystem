#pragma once
#include <iostream>
#include <string>
#include "ClsPerson.h"
#include "ClsString.h"
#include <vector>
#include <fstream>
#include <iomanip>
#include "ClsUtil.h"
#include"clsInputValidate.h"
#include "Global.h"
using namespace std;
class clsBankClient :public clsPerson
{
private:
    enum enMode { EmptyMode = 0, UpdateMode = 1,AddNewClient=2,DeleteMode=3 };
    enMode _Mode;
    string _AccountNumber;
    string _PinCode;
    double _AccountBalance;
    bool _MarkedForDelete = false;
    struct StTransferLogRecord;
    static StTransferLogRecord _ConvertTransferRegisterLineToRecord(string Line, string Seperator = "#//#")
    {
        StTransferLogRecord TransferLogRecord;


        vector <string> TransferRegisterDataLine = clsString::Split(Line, Seperator);

        TransferLogRecord.DateTime = TransferRegisterDataLine[0];
        TransferLogRecord.SourceAccountNumber = TransferRegisterDataLine[1];
        TransferLogRecord.DestinationAccountNumber = TransferRegisterDataLine[2];
        TransferLogRecord.Amount = stod(TransferRegisterDataLine[3]);
        TransferLogRecord.SrcAccountBalance = stod(TransferRegisterDataLine[4]);
        TransferLogRecord.DesAccountBalance = stod(TransferRegisterDataLine[5]);
        TransferLogRecord.UserName = TransferRegisterDataLine[6];

        return TransferLogRecord;

    }

    static string _ConverClientObjectToLine(clsBankClient Client, string Seperator = "#//#")
    {

        string stClientRecord = "";
        stClientRecord += Client.FirstName + Seperator;
        stClientRecord += Client.LastName + Seperator;
        stClientRecord += Client.Email + Seperator;
        stClientRecord += Client.Phone + Seperator;
        stClientRecord += Client.AccountNumber() + Seperator;
        stClientRecord += Client.PinCode + Seperator;
        stClientRecord += to_string(Client.AccountBalance);

        return stClientRecord;

    }
    static clsBankClient _ConvertLinetoClientObject(string Line, string Seperator = "#//#")
    {
        vector<string> vClientData;
        vClientData = clsString::Split(Line, Seperator);

        return clsBankClient(enMode::UpdateMode, vClientData[0], vClientData[1], vClientData[2],
            vClientData[3], vClientData[4], vClientData[5], stod(vClientData[6]));

    }
    
    static clsBankClient _GetEmptyClientObject()
    {
        return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
    }
    static void _SaveClientDataToFile(vector <clsBankClient>vClient) {
        fstream MyFile;
        MyFile.open("Clients.txt", ios::out);
        string dataLine;
        if (MyFile.is_open()) {

            for (clsBankClient C : vClient) {
                if (C._MarkedForDelete == false) {

                dataLine = _ConverClientObjectToLine(C);
                MyFile << dataLine << endl;
                }

            }
            MyFile.close();
        }

    }
    static vector <clsBankClient>_LoadDataFromFile() {
        vector <clsBankClient>VClient;
        fstream MyFile;
        MyFile.open("Clients.txt", ios::in);
        if (MyFile.is_open()) {

            string Line;
            while (getline(MyFile,Line)) {
                clsBankClient client = _ConvertLinetoClientObject(Line);
                VClient.push_back(client);

            }
            MyFile.close();

        }
        return VClient;
    }
    void _addNew() {
        _AddDataLineToFile(_ConverClientObjectToLine(*this));
    }

    string _PrepareTransferRecord(double amount, clsBankClient& DestinationClient, string Seperator = "#//#")
    {
        string TransferRecord = "";
        TransferRecord += clsDate::GetSystemDateTimeString() + Seperator;
        TransferRecord += this->AccountNumber() + Seperator;
        TransferRecord += DestinationClient.AccountNumber() + Seperator;
        TransferRecord += to_string(amount) + Seperator;
        TransferRecord += to_string(this->AccountBalance) + Seperator;
        TransferRecord += to_string(DestinationClient.AccountBalance) + Seperator;
        TransferRecord += CurrentUser.UserName;

        return TransferRecord;
    }

    void _AddDataLineToFile(string  stDataLine)
    {
        fstream MyFile;
        MyFile.open("Clients.txt", ios::out | ios::app);

        if (MyFile.is_open())
        {

            MyFile << stDataLine << endl;

            MyFile.close();
        }

    }

    void _Update() {
        vector <clsBankClient>_vClient;
        _vClient = _LoadDataFromFile();

        for (clsBankClient & c : _vClient) {

            if (c.AccountNumber() == AccountNumber()) {

                c = *this;
                break;
            }
        }

    }
public:
    struct StTransferLogRecord {
        string DateTime;
        string SourceAccountNumber;
        string DestinationAccountNumber;
        double Amount;
        double SrcAccountBalance;
        double DesAccountBalance;
        string UserName;
    };


  static  void ReadClientInfo(clsBankClient& client) {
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
    clsBankClient(enMode Mode, string FirstName, string LastName,
        string Email, string Phone, string AccountNumber, string PinCode,
        double AccountBalance) :
        clsPerson(FirstName, LastName, Email, Phone)
    {
        _Mode = Mode;
        _AccountNumber = AccountNumber;
        _PinCode = PinCode;
        _AccountBalance = AccountBalance;
    }
  
   

    bool IsEmpty()
    {
        return (_Mode == enMode::EmptyMode);
    }

    string AccountNumber()
    {
        return _AccountNumber;
    }

    void SetPinCode(string PinCode)
    {
        _PinCode = PinCode;
    }

    string GetPinCode()
    {
        return _PinCode;
    }

    __declspec(property(get = GetPinCode, put = SetPinCode)) string PinCode;

    void SetAccountBalance(double AccountBalance)
    {
        _AccountBalance = AccountBalance;
    }

    double GetAccountBalance()
    {
        return _AccountBalance;
    }

    __declspec(property(get = GetAccountBalance, put = SetAccountBalance)) double AccountBalance;

    static clsBankClient Find(string AccountNumber)
    {
        fstream MyFile;
        MyFile.open("Clients.txt", ios::in);//read Mode

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsBankClient Client = _ConvertLinetoClientObject(Line);
                if (Client.AccountNumber() == AccountNumber)
                {
                    MyFile.close();
                    return Client; 
                }
            }
            MyFile.close();
        }
        return _GetEmptyClientObject();
    }
    
    static clsBankClient Find(string AccountNumber, string PinCode)
    {
        fstream MyFile;
        MyFile.open("Clients.txt", ios::in);//read Mode

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsBankClient Client = _ConvertLinetoClientObject(Line);
                if (Client.AccountNumber() == AccountNumber && Client.PinCode == PinCode)
                {
                    MyFile.close();
                    return Client;
                }
            }

            MyFile.close();

        }
        return _GetEmptyClientObject();
    }

    enum enSaveResults{svFaildEmptyObject=0,svSucceseded=1,SvFaildIsalreadyExist=2};

    enSaveResults Save() {

        switch (_Mode) {
        case enMode::EmptyMode: {

            return enSaveResults::svFaildEmptyObject;
            break;
        }
        case enMode::UpdateMode: {
            _Update();

            return enSaveResults::svSucceseded;
            break;
        }
        case enMode::AddNewClient: {
            if (clsBankClient::IsClientExist(AccountNumber())) {
                return enSaveResults::SvFaildIsalreadyExist;
            }
            else {
                _addNew();
                _Mode = enMode::UpdateMode;
                return enSaveResults::svSucceseded;
            }
        }

       }


    }

    static bool IsClientExist(string AccountNumber)
    {
        clsBankClient Client1 = clsBankClient::Find(AccountNumber);
        return (!Client1.IsEmpty());
    }

    static clsBankClient GetAddNewClientObject(string accountNumber) {
        return clsBankClient(enMode::AddNewClient, "", "", "", "", accountNumber, "",0);
    }

    void Deposit(double Amount)
    {
        _AccountBalance += Amount;
        Save();
    }

    bool Withdraw(double Amount)
    {
        if (Amount > _AccountBalance)
        {
            return false;
        }
        else
        {
            _AccountBalance -= Amount;
            Save();
        }

    }
    bool Delete() {
      vector<clsBankClient>_vClient;
      _vClient = _LoadDataFromFile();
      for (clsBankClient& C : _vClient) {
          if (C.AccountNumber() == _AccountNumber) {
              C._MarkedForDelete = true;
              break;
          }
      }
      _SaveClientDataToFile(_vClient);
      *this = _GetEmptyClientObject();
      return true;
  }

    static vector<clsBankClient> getClientListFromFile() {
      return _LoadDataFromFile();
      
  }

    static double GetTotalBalances()
    {
        vector <clsBankClient> vClients = clsBankClient::getClientListFromFile();

        double TotalBalances = 0;

        for (clsBankClient Client : vClients)
        {

            TotalBalances += Client.AccountBalance;
        }

        return TotalBalances;
    }

    bool Transfer(float Amount, clsBankClient& DestinationClient) {
        if (Amount > AccountBalance) {
            return false;
        }
        Withdraw(Amount);
        DestinationClient.Deposit(Amount);
        return true;
    }

    void RegisterTransfer( double amount, clsBankClient& DestinationClient)
    {
        string stDataLine = _PrepareTransferRecord(amount,DestinationClient);

        fstream MyFile;
        MyFile.open("TransferRegister.txt", ios::out | ios::app);

        if (MyFile.is_open())
        {
            MyFile << stDataLine << endl;
            MyFile.close();
        }

    }

    static  vector <StTransferLogRecord> GetTransfersLogList()
    {
        vector <StTransferLogRecord> vTransferLogRecord;

        fstream MyFile;
        MyFile.open("TransferRegister.txt", ios::in);//read Mode

        if (MyFile.is_open())
        {

            string Line;

            StTransferLogRecord TransferRecord;

            while (getline(MyFile, Line))
            {

                TransferRecord = _ConvertTransferRegisterLineToRecord(Line);

                vTransferLogRecord.push_back(TransferRecord);

            }

            MyFile.close();

        }

        return vTransferLogRecord;

    }
};
