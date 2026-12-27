#include "driver.h"
#include <iostream> // remove later on

driver::driver (char* file_)
    :   MEMORY(file_)
{

}

driver::driver ()
{
    std::cout<<"Pick a game to play from the storage!"<<std::endl;
}