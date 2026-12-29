#include "driver.h"
#include <iostream>

int main (int argc, char* argv[])
{
    std::cout<<"Starting emulator...."<<std::endl;
    
    if (argc==2)
    driver DRIVER(argv[1]);
    else
    driver DRIVER;

    std::cout<<"Emulator stopped peacefully!"<<std::endl;
}