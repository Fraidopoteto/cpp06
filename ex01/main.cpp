#include <iostream>
#include "Serializer.hpp"

int main() {
	Data original;
	original.id = 42;
	original.name = "TestObject";

	std::cout << "Original Adresse:  " << &original << std::endl;
	std::cout << "Original Werte:    id=" << original.id << ", name=" << original.name << std::endl;

	uintptr_t raw = Serializer::serialize(&original);
	std::cout << "Serialized (uint): " << raw << std::endl;

	Data* restored = Serializer::deserialize(raw);
	std::cout << "Restored Adresse:  " << restored << std::endl;
	std::cout << "Restored Werte:    id=" << restored->id << ", name=" << restored->name << std::endl;

	if (restored == &original)
		std::cout << "SUCCESS: Pointers are the same!" << std::endl;
	else
		std::cout << "ERROR: Pointers are different!" << std::endl;

	return 0;
}
