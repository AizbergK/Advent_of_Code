#include "include_everything.h"

using data_type = int;

void run_program(std::string const& input, std::string_view comment);
void read_data(std::string const& input_path, data_type& data);
std::uint64_t part_one(data_type& data);
std::uint64_t part_two(data_type& data);

int main()
{
    // 00.000µs : input day00
    // 00.000µs : part1
    // 00.000µs : part2
    run_program(TEST_PATH, "test input");
    run_program(INPUT_PATH, "input day00");

    return 0;
}

void run_program(std::string const& input, std::string_view comment)
{
    data_type data{};

    TimerUtility timer, part1_timer, part2_timer;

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


}

std::uint64_t part_one(data_type& data)
{
    std::uint64_t result{};



    return result;
}

std::uint64_t part_two(data_type& data)
{
    std::uint64_t result{};



    return result;
}