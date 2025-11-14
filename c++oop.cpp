#include <iostream>
#include "ClsLoginScreen.h"
#include"clsAddNewUserScreen.h"
using namespace std;

int main()
{
	
	while (true) {

		if (!ClsLoginScreen::ShowLoginScreen()) {
			break;
		}
		return 0;
	}
}
