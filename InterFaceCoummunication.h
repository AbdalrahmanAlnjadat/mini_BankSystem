#pragma once
#include<iostream>
#include<string>
using namespace std;
class InterFaceCoummunication
{
public:

	virtual void SendEmail(string title, string body) = 0;
	virtual void SendSms(string title, string body) = 0;

};

