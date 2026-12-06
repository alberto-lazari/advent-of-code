#include "button.h"

#include <algorithm>
#include <iostream>
#include <print>
#include <set>
#include <string>
#include <unordered_set>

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
                //     std::ranges::for_each(button_sequence, [](const auto& button)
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
