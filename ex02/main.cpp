#include "Functions.hpp"


int main() {
	Base *Class = generate();

	identify(Class);
	identify(*Class);

	delete Class;
	return 0;
}