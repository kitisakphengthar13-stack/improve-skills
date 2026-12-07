export module mo;

export class Foo {
private:
    int result = -10;

public:
    inline static int re_class = 100;
    int re_public = 100;

public:
    void add(int i, int j) {
        result = i + j;
    }

    void subtract(int i, int j) {
        result = i - j;
    }

    int get_result() const {
        return result;
    }
};