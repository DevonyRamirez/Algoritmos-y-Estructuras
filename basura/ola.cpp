#include <iostream>
#include <cstdlib>
#include <ctime>
 
int main()
{
    srand(time(NULL));
    int rand = std::rand(0,99);
 
    std::cout << rand << std::endl;
 
    return 0;
}