#pragma once
#include <iostream>
#include<string>
#include"ClsScreen.h"
#include <iomanip>
#include "clsInputValidate.h"
#include"ClsListCurrencies.h"
#include"ClsFindCurrency.h"
#include"ClsUpdateCurrencyRate.h"
#include"ClsCurrencyCalculator.h"
using namespace std;
class ClsCurrencyMainScreen :protected clsScreen
{

private:
	enum enCurrencyMenuOptions {
		eListCurrency = 1,
		eFindCurrency = 2,
		eUpdateRate = 3,
		eCurrencyCalculator = 4,
		eExit = 5
	};

	static int _ReadCurrencyMenuOptions() {
		cout << setw(37) << left << "" << "Choose what do you want to do? [1 to 5]? ";
		int Choice = clsInputValidate::ReadIntNumberBetween(1, 5, "Enter Number between 1 to 5? ");
		return Choice;
	}

	static void ShowListCurrenciesScreen() {
		//cout << "here will be list currency" << endl;
		ClsListCurrencies::showLisCurrenciesScreen();
	}
	static void ShowFindCurrencyScreen() {
		//cout << "here will be find currency" << endl;
		ClsFindCurrency::ShowFindCurrencyScreen();
	}
	static void ShowUpdateRateScreen() {
		//cout << "here will be Update Rate" << endl;
		ClsUpdateCurrencyRate::ShowUpdateCurrencyRate();
	}
	static void ShowCurrencyCalculator() {
		//cout << "here will be Currency calc" << endl;
		clsCurrencyCalculatorScreen::ShowCurrencyCalculatorScreen();
	}
	static  void _GoBackToMainMenue()
	{
		cout << setw(37) << left << "" << "\n\tPress any key to go back to Main Menue...\n";

		system("pause>0");
		ShowMainMenuScreen();
	}
	static void _PreformCurrencyMenuOptions(enCurrencyMenuOptions enOptions) {

		switch (enOptions) {
		case enCurrencyMenuOptions::eListCurrency:
			system("cls");
			ShowListCurrenciesScreen();
			_GoBackToMainMenue();
			break;
		case enCurrencyMenuOptions::eFindCurrency:
			system("cls");
			ShowFindCurrencyScreen();
			_GoBackToMainMenue();
			break;
		case enCurrencyMenuOptions::eUpdateRate:
			system("cls");
			ShowUpdateRateScreen();
			_GoBackToMainMenue();
			break;
		case enCurrencyMenuOptions::eCurrencyCalculator:
			system("cls");
			ShowCurrencyCalculator();
			_GoBackToMainMenue();
			break;
		case enCurrencyMenuOptions::eExit:
		{

		}
		}
	}

public :
	static void ShowMainMenuScreen() {
		system("cls");
		_DrawScreenHeader("\t\tCurrency Exhange Menue Screen");

		cout << setw(37) << left << "" << "===========================================\n";
		cout << setw(37) << left << "" << "\t\t\tCurrency Exhange Menue\n";
		cout << setw(37) << left << "" << "===========================================\n";
		cout << setw(37) << left << "" << "\t[1] List Currencies.\n";
		cout << setw(37) << left << "" << "\t[2] Find Currency.\n";
		cout << setw(37) << left << "" << "\t[3] Update Rate.\n";
		cout << setw(37) << left << "" << "\t[4] Currency Calculator.\n";
		cout << setw(37) << left << "" << "\t[5] Main Menue.\n";
		cout << setw(37) << left << "" << "===========================================\n";

		_PreformCurrencyMenuOptions((enCurrencyMenuOptions)_ReadCurrencyMenuOptions());
	}
};

