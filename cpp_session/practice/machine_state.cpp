#include <print>

enum class State {
    Idle,
    Running,
    Stopped
};

int main() {
    State state = State::Running;

    switch (state) {
        case State::Idle:
            std::println("Waiting for input");
            break;
        case State::Running:
            std::println("Processing");
            break;
        case State::Stopped:
            std::println("Machine stopped");
            break;
    }
}
