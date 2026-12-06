#include <algorithm>
#include <iostream>
#include <print>
#include <set>
#include <sstream>
#include <string>
#include <string_view>
#include <unordered_set>
#include <variant>

class Button {
public:
    struct Number { int A; };
    struct Multiply { int A; };
    struct Divide { int A; };
    struct Replace { int A, B; };
    struct Octal {};
    struct Backspace {};
    // No-press
    struct Nop {};

    using ButtonType = std::variant<Number, Multiply, Divide, Replace, Octal, Backspace, Nop>;

private:
    const ButtonType internal_button;

public:
    constexpr Button(ButtonType&& ibutton)
        : internal_button(ibutton) {}

    static constexpr Button from_string(const std::string& button_str)
    {
        if (button_str.find("oct") != button_str.npos) { return { Octal{} }; }
        if (button_str.find("bksp") != button_str.npos) { return { Backspace{} }; }

        std::istringstream ss{button_str};
        int A;
        while (!(ss >> A)) {
            if (ss.eof()) {
                return { Nop{} };
            }
            ss.clear();
            ss.ignore(1);
        }

        if (button_str.find("*") != button_str.npos) { return { Multiply{A} }; }
        if (button_str.find("/") != button_str.npos) { return { Divide{A} }; }

        int B;
        while (!(ss >> B)) {
            if (ss.eof()) {
                return { Number{A} };
            }
            ss.clear();
            ss.ignore(1);
        }

        if (button_str.find("->") != button_str.npos) { return { Replace{A, B} }; }

        return { Nop{} };
    }

    constexpr int press(int current = 0) const
    {
        const int next = std::visit([current](const auto& button) mutable
        {
            using T = std::decay_t<decltype(button)>;

            if constexpr (std::is_same_v<T, Number>) {
                return current * 10 + button.A;
            }
            if constexpr (std::is_same_v<T, Backspace>) {
                return current / 10;
            }
            if constexpr (std::is_same_v<T, Multiply>) {
                return current * button.A;
            }
            if constexpr (std::is_same_v<T, Divide>) {
                return button.A != 0 ? current / button.A : current;
            }
            if constexpr (std::is_same_v<T, Replace>) {
                if (button.A == 0 && current == 0) {
                    return button.B;
                }
                int next = 0;
                for (unsigned multiplier = 1; current != 0; multiplier *= 10) {
                    // Get current right digit
                    int digit = current % 10;
                    // Then remove it
                    current /= 10;

                    if (digit == button.A) {
                        // Replace digit with the new one
                        digit = button.B;
                    }

                    // Add new digit to the left
                    next += digit * multiplier;
                }
                return next;
            }
            if constexpr (std::is_same_v<T, Octal>) {
                return std::stoi(std::format("{:o}", current));
            }

            return current;
        }, internal_button);

        return next <= 9999 ? next : current;
    }

    constexpr int priority() const noexcept
    {
        return std::visit([](const auto& button)
        {
            using T = std::decay_t<decltype(button)>;

            if constexpr (std::is_same_v<T, Number>) { return 0; }
            if constexpr (std::is_same_v<T, Replace>) { return 0; }

            // These require a value != 0 to have an effect, otherwise they are equivalent
            if constexpr (std::is_same_v<T, Multiply>) { return 1; }
            if constexpr (std::is_same_v<T, Divide>) { return 1; }
            if constexpr (std::is_same_v<T, Octal>) { return 1; }
            if constexpr (std::is_same_v<T, Backspace>) { return 1; }

            return 2;
        }, internal_button);
    }

    constexpr bool operator<(const Button& other) const noexcept { return priority() < other.priority(); }

    constexpr std::string to_string() const noexcept
    {
        return std::visit([](const auto& button) -> std::string
        {
            using T = std::decay_t<decltype(button)>;

            if constexpr (std::is_same_v<T, Number>) {
                return std::format("[{}]", button.A);
            }
            else if constexpr (std::is_same_v<T, Backspace>) {
                return "[bksp]";
            }
            else if constexpr (std::is_same_v<T, Multiply>) {
                return std::format("[*{}]", button.A);
            }
            else if constexpr (std::is_same_v<T, Divide>) {
                return std::format("[/{}]", button.A);
            }
            else if constexpr (std::is_same_v<T, Replace>) {
                return std::format("[{}->{}]", button.A, button.B);
            }
            else if constexpr (std::is_same_v<T, Octal>) {
                return "[oct]";
            }

            return "[nop]";
        }, internal_button);
    }
};

int main()
{
    // Put the three no-presses for allowing empty spaces
    std::multiset<Button> buttons = {{ Button::Nop{} }, { Button::Nop{} }, { Button::Nop{} }};
    for (std::string button_str; std::getline(std::cin, button_str, ' ');) {
        buttons.emplace(Button::from_string(button_str));
    }

    std::unordered_set<int> numbers;
    for (const auto& button1 : buttons) {
        if (button1.priority() > 0) {
            break;
        }
        for (const auto& button2 : buttons) {
            if (button2.priority() > 1) {
                break;
            }
            for (const auto& button3 : buttons) {
                int number = 0;
                const Button button_sequence[] = { button1, button2, button3 };
                std::ranges::for_each(button_sequence, [&number](const auto& button)
                {
                    number = button.press(number);
                });

                const auto [_, inserted] = numbers.emplace(number);
                // if (inserted) {
                //     std::print(stderr, "{}:\t", number);
                //     std::ranges::for_each(button_sequence, [&number](const auto& button)
                //     {
                //         std::print(stderr, "{}", button.to_string());
                //     });
                //     std::println(stderr, "");
                // }
            }
        }
    }

    std::println("{}", std::ranges::fold_left(numbers, 0, std::plus<int>()));

    return 0;
}
