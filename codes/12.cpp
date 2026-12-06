#include <print>

class Document {
public:
    void print_name() {
        std::println("Document");
    }
};

class Book : public Document {
public:
    void print_name() {
        std::println("Book");
    }
};

int main() {
    Book book;

    book.print_name();
    book.Document::print_name();

    return 0;
}