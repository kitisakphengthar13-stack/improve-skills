#include <print>
#include <stack>
#include <string>

bool balanced(const std::string& expression) {
    std::stack<char> brackets;

    for (char ch : expression) {
        if (ch == '(' || ch == '[' || ch == '{') {
            brackets.push(ch);
        }
        else if (ch == ')' || ch == ']' || ch == '}') {
            if (brackets.empty())
                return false;

            char opening = brackets.top();
            if ((ch == ')' && opening != '(') ||
                (ch == ']' && opening != '[') ||
                (ch == '}' && opening != '{'))
                return false;

            brackets.pop();
        }
    }

    return brackets.empty();
}

int main() {
    std::println("{}", balanced("([{}])"));
    std::println("{}", balanced("([)]"));
}
