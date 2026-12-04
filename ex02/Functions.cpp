#include <iostream>
#include <cstdlib>
#include <exception>
#include "functions.hpp"
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"

Base* generate(void) {
	// TODO: Zufallszahl zwischen 0 und 2 würfeln (std::rand() % 3)
	// TODO: Je nach Zahl new A(), new B() oder new C() zurückgeben
	return NULL;
}

void identify(Base* p) {
	// TODO: Mit dynamic_cast<A*>(p), dynamic_cast<B*>(p), dynamic_cast<C*>(p) prüfen
	// TODO: Wenn der zurückgegebene Pointer != NULL ist, "A", "B" oder "C" ausgeben
}

void identify(Base& p) {
	// WICHTIG: Hier darf KEIN Pointer vorkommen (also auch kein &p oder NULL)!
	// TODO: Jeweils mit try { (void)dynamic_cast<A&>(p); ... } catch (std::exception&) {}
	//       für A, B und C prüfen und den passenden Buchstaben ausgeben.
}
