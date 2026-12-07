#include <iostream>

int counter() {
	static int count = 0;
	return ++count;
}

int main() {
	for (int i = 0; i < 5; i++) {
		std::cout << counter() << std::endl;
	}
}