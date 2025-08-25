#include "Data.hpp"
#include "Serializer.hpp"
#include <iostream>

int main()
{
	Data d1(1, "No1");
	Data d2(2, "No2");
	uintptr_t raw1 = Serializer::serialize(&d1);
	uintptr_t raw2 = Serializer::serialize(&d2);
	std::cout << "d1 Serialized is " << raw1 << std::endl;
	std::cout << "d2 Serialized is " << raw2 << std::endl;
	Data *p1 = Serializer::deserialize(raw1);
	Data *p2 = Serializer::deserialize(raw2);
	std::cout << "After Deserialized:\n";
	std::cout << "p1 is " << p1 << std::endl;
	std::cout << "p1 data is " << p1->id << " " << p1->name << std::endl;
	std::cout << "p2 pointer is " << p2 << std::endl;
	std::cout << "p2 data is " << p2->id << " " << p2->name << std::endl;
	if (p1 == &d1 && p2 == &d2)
		std::cout << "Success: Deserialized pointer matches original pointer." << std::endl;
	else
		std::cout << "Error: Pointers do not match!" << std::endl;
	return (0);
}