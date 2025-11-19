#pragma once
#include<iostream>
#include<string>
#include"ClsScreen.h"
#include"ClsCurrency.h"
#include"clsInputValidate.h"
#include<iomanip>
using namespace std;
class ClsUpdateCurrencyRate:protected clsScreen
{
private:
	static void _PrintCurrency(clsCurrency Currency)
	{
		if (!Currency.IsEmpty()) {
			cout << "\nCurrency Card:\n";
			cout << "_____________________________\n";
			cout << "\nCountry    : " << Currency.Country();
			cout << "\nCode       : " << Currency.CurrencyCode();
			cout << "\nName       : " << Currency.CurrencyName();
			cout << "\nRate(1$) = : " << Currency.Rate();

			cout << "\n_____________________________\n";
		}
		else
		{
			cout << "\nCurrency Was not Found :-(\n";

		}
	}
	static string ReadCurrencyNewCode() {
		cout << left << "enter Currency Code: ";
		string Choice = clsInputValidate::ReadString();
		return Choice;
	}
	static float ReadNewCurrencyRate() {
		cout << left << "enter the new currency Rate: ";
		float Choice = clsInputValidate::ReadFloatNumber();
		return Choice;
	}
	public:
		static void ShowUpdateCurrencyRate() {
			_DrawScreenHeader("Currency Update Rate Screen");
			string RateCode = ReadCurrencyNewCode();
			clsCurrency Currency = clsCurrency::FindByCode(RateCode);
			_PrintCurrency(Currency);

			Currency.UpdateRate(ReadNewCurrencyRate());
			_PrintCurrency(Currency);
			cout << "are you sure you want to update the rate of this currency Y or n ?" << endl;
			char Answer = 'n';
			cin >> Answer;
			if (Answer == 'y' || Answer == 'Y') {
				cout << "\n\nUpdate Currency Rate";
				cout << "\n_______________________" << endl;
				Currency.UpdateRate(ReadNewCurrencyRate());
				cout << "\nCurrency Updated Successfuly\n" << endl;
				_PrintCurrency(Currency);

			}


		}

	
};

