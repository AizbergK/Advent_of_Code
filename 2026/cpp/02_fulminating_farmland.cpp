#include "include_everything.h"

using data_type = std::string;

void run_program(std::string const& input, std::string_view comment);
void read_data(std::string const& input_path, data_type& data);
std::uint64_t part_one(data_type& data);
std::uint64_t part_two(data_type& data);

int main()
{
    // 82.700µs  : input day02
    // 6.500µs   : part1
    // 6.900µs   : part2
    run_program(TEST_PATH, "test input");
    run_program(INPUT_PATH, "input day02");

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
    std::getline(input, data);
}

inline std::int8_t get_ch_code(char c)
{
    switch (c)
    {
    case 'r': return 0; break;
    case 'o': return 1; break;
    case 'y': return 2; break;
    case 'g': return 3; break;
    case 'b': return 4; break;
    case 'v': return 5; break;
    default : return -1;
    }
}

//from roygbv to roygbv
constexpr std::array<std::int8_t, 36> move{
    6, 1, 2, 3, 4, 5,
    5, 6, 1, 2, 3, 4,
    4, 5, 6, 1, 2, 3,
    3, 4, 5, 6, 1, 2,
    2, 3, 4, 5, 6, 1,
    1, 2, 3, 4, 5, 6,
};

std::uint64_t part_one(data_type& data)
{
    std::uint64_t result{};

    int8_t cur_pos{};
    for (auto const c : data)
    {
        auto const next_pos{ get_ch_code(c) };
        result += move[6 * cur_pos + next_pos];
        cur_pos = next_pos;
    }

    return result;
}

std::uint64_t part_two(data_type& data)
{
    std::uint64_t result{};

    std::array<std::int32_t, 6> counts{ 1 };
    for (auto const c : data)
    {
        ++counts[get_ch_code(c)];
    }
    for (auto const c : counts)
    {
        if (c) result += (c - 1) * 6;
    }

    std::int8_t cur_pos{};
    for (std::int8_t i{ 5 }; i > 0; --i)
    {
        if (counts[i])
        {
            result += move[6 * cur_pos + i];
            cur_pos = i;
        }
    }

    return result;
}