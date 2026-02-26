#include <iostream>
#include <exception>
#include "IDatabase.h"
#include "Server.h"


int main()
{
	try
	{
		Server myServer; // initialize the server & the constructor is running the communicator.
	}
	catch (const std::exception& e)
	{
		std::cout << e.what(); // information from error printed.
	}
	return 0;

}