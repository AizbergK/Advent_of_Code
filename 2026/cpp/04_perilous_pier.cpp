#include "include_everything.h"

using data_type = std::vector<std::string>;

void run_program(std::string const& input, std::string_view comment);
void read_data(std::string const& input_path, data_type& data);
std::uint64_t part_one(data_type& data);
std::uint64_t part_two(data_type& data);

int main()
{
    // 518.300µs : input day04
    // 268.500µs : part1
    // 4.878ms   : part2
    run_program(TEST_PATH, "test input");
    run_program(INPUT_PATH, "input day04");

    return 0;
}

void run_program(std::string const& input, std::string_view comment)
{
    data_type data{};

    TimerUtility timer;

    // Read and parse input
    timer.startTimer();
    read_data(input, data);
    timer.getDuration(comment);

    // Part one
    timer.startTimer();
    auto const part_one_result = part_one(data);
    timer.getDuration("part1");

    // Part two
    timer.startTimer();
    auto const part_two_result = part_two(data);
    timer.getDuration("part2");

    // Print results
    std::println("{0}\n{1}\n", part_one_result, part_two_result);
}

void read_data(std::string const& input_path, data_type& data)
{
    std::ifstream input(input_path);

    std::string ipt{};
    while (std::getline(input, ipt)) {
        data.emplace_back(ipt);
    }
}

std::uint64_t get_barcode_val(std::string_view const code)
{
    std::string ins{ '?' };
    for (std::int32_t i{ 0 }; i != code.size(); ++i)
    {
        if (ins[i % ins.size()] == '?') 
        {
            ins[i % ins.size()] = code[i];
        }
        if (code[i] != ins[i % ins.size()] && code[i] != '?')
        {
            i = -1;
            ins = std::string(ins.size() + 1, '?');
        }
    }
    return ins.size();
}

std::uint64_t part_one(data_type& data)
{
    std::uint64_t result{};
    for (auto const &str : data)
        result += get_barcode_val(str);
    return result;
}

std::uint64_t part_two(data_type& data)
{
    std::string const the_barcode{ std::from_range, std::views::join(data) };
    return get_barcode_val(the_barcode);
}