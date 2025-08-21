#include <windows.h>
#include <iostream>

#define color SetConsoleTextAttribute
using namespace std;

main()
{
	HANDLE hConsole = GetStdHandle( STD_OUTPUT_HANDLE );

		
	color(hConsole, 116);
	cout<<"Color"<<endl;

};