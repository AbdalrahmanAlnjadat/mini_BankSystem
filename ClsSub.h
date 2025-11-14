#pragma once
#include <iostream>
using namespace std;
class ClsSub {
private:
	string name;
	int age;
	float salary;
public:
	ClsSub(string name, int age, float salary) {
		this->name = name;
		this->age = age;
		this->salary = salary;
	}
	void print() {
		cout << name << endl;
		cout << age << endl;
		cout << salary << endl;

	}
	void setName(string name) {
		this->name = name;
	}
	void setAge(int age) {
		this->age = age;
	}
	void setSalary(float salary) {
		this->salary = salary;
	}
};

