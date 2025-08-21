#include <windows.h>
#include <iostream>

#define color SetConsoleTextAttribute
using namespace std;

main()
{
	float cont=-1;
	HANDLE hConsole = GetStdHandle( STD_OUTPUT_HANDLE );
	
	for (int i = 0; i < 243; i++)
	{
		cont++;
		color(hConsole, i);
		cout<<"Color"<<cont<<endl;
	}

};