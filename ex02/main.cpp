#include "Base.hpp"
#include <iostream>
#include <cstdlib>
#include <ctime>

Base *generate(void)
{
	int r = std::rand() % 3;
	switch (r)
	{
		case 0: return new A;
		case 1: return new B;
		case 2: return new C;
	}
	return (NULL);
}

void identify(Base* p)
{
    if (dynamic_cast<A*>(p))
        std::cout << "A" << std::endl;
    else if (dynamic_cast<B*>(p))
        std::cout << "B" << std::endl;
    else if (dynamic_cast<C*>(p))
        std::cout << "C" << std::endl;
    else
        std::cout << "Unknown" << std::endl;
}


void identify(Base &p)
{
	try
	{
		A& a = dynamic_cast<A&>(p);
		(void)a;
		std::cout << "A" << std::endl;
		return ;
	}
	catch (const std::exception &e)
	{
	}
	try
	{
		B& b = dynamic_cast<B&>(p);
		(void)b;
		std::cout << "B" << std::endl;
		return ;
	}
	catch (const std::exception &e)
	{
	}
	try
	{
		C& c = dynamic_cast<C&>(p);
		(void)c;
		std::cout << "C" << std::endl;
		return ;
	}
	catch (const std::exception &e)
	{
	}
	std::cout << "Unknown" << std::endl;
}

int main()
{
	std::srand(std::time(NULL));
	Base *obj = generate();
	if (obj == NULL)
		return (1);
	std::cout << "Identify with pointer: ";
	identify(obj);
	std::cout << "Identify with reference: ";
	identify(*obj);
	delete obj;
	return (0);
}