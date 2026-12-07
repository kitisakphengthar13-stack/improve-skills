#include <iostream>

void _while() {
	int i = 1;

	while (true) {
		std::cout << i << "\n";
		i++;

		if (i == 10+1) {
			break;
		}
	}
}

void _do() {
	int i = 1;
	
	do {
		std::cout << i << "\n";
		i++;
	} while (i < 10+1);
}

int main() {
	_while();
	_do();
}