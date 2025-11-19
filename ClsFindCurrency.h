#pragma once
#include <iostream>
#include <string>
#include"ClsScreen.h"
#include"ClsCurrency.h"
#include<iomanip>
#include"clsInputValidate.h"
using namespace std;
class ClsFindCurrency:protected clsScreen
{
private:
	enum enFindOptions {
		eByCode = 1,
		eBycountry = 2,
	};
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
	static int ReadFindCurrencyOption() {
		cout <<left<< "Find:by [1]Code or country [2]? ";
		int Choice = clsInputValidate::ReadIntNumberBetween(1, 2, "Enter Number between 1 to 2? ");
		return Choice;
	}
	static string ReadCurrencyCodeOrString(string title) {
		string codeOrCountry;
		cout << title << endl;
		cin >> codeOrCountry;
		return codeOrCountry;
	}

	static void PerformFindcurrencyOption(enFindOptions findOptions) {

		switch (findOptions) {
		case enFindOptions::eByCode:
			
			_PrintCurrency( clsCurrency::FindByCode(ReadCurrencyCodeOrString("please enter Currency Code: ")));

			break;
		case enFindOptions::eBycountry:
			_PrintCurrency(clsCurrency::FindByCountry(ReadCurrencyCodeOrString("please enter Currency Country: ")));
			break;
		}
	}

public :
	static void ShowFindCurrencyScreen() {
		system("cls");
		string Title = "\t Find Currency Screen" ;

		_DrawScreenHeader(Title);
		cout << endl;
		PerformFindcurrencyOption((enFindOptions)ReadFindCurrencyOption());



	}
};

