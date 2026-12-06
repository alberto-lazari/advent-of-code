#include "button.h"

#include <iostream>
#include <print>
#include <unordered_set>
#include <vector>

constexpr void iterate(const std::vector<Button>& buttons, std::unordered_set<int>& numbers, const int initial = 0)
{
    for (const auto& button : buttons) {
        const auto number = button.press(initial);
        const auto [_, inserted] = numbers.emplace(number);
        if (inserted) {
            iterate(buttons, numbers, number);
        }
    }
}

int main()
{
    std::vector<Button> buttons;
    for (std::string button_str; std::getline(std::cin, button_str, ' ');) {
        buttons.push_back(Button::from_string(button_str));
    }

    std::unordered_set<int> numbers = { 0 };
    iterate(buttons, numbers);

    std::println("{}", std::ranges::fold_left(numbers, 0, std::plus<int>()));

    return 0;
}
