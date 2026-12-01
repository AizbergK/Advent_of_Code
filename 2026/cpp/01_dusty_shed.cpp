#include "include_everything.h"

using data_type = std::vector<std::int32_t>;

void run_program(const std::string& input, std::string_view comment);
void read_data(const std::string& input_path, data_type& data);
std::uint64_t part_one(data_type& data);
std::uint64_t part_two(data_type& data);

int main()
{
    // 636.700µs : input day01
    // 47.800µs  : part1
    // 35.100µs  : part2
    run_program(TEST_PATH, "test input");
    run_program(INPUT_PATH, "input day01");

    return 0;
}

void run_program(const std::string& input, std::string_view comment)
{
    data_type data{};

    TimerUtility timer;

    // Read and parse input
    timer.startTimer();
    read_data(input, data);
    timer.getDuration(comment);

    // Part one
    timer.startTimer();
    const auto part_one_result = part_one(data);
    timer.getDuration("part1");

    // Part two
    timer.startTimer();
    const auto part_two_result = part_two(data);
    timer.getDuration("part2");

    // Print results
    std::println("{0}\n{1}\n", part_one_result, part_two_result);
}

void read_data(const std::string& input_path, data_type& data)
{
    std::ifstream input(input_path);

    std::int32_t ipt{};
    while (input >> ipt)
    {
        data.emplace_back(ipt);
    }
}

std::uint64_t part_one(data_type& data)
{
    std::uint64_t result{ 1 };

    std::unordered_map<int, int> ids{};
    for (auto& id : data)
    {
        ids.find(id) == ids.end() ? ids[id] = 1 : ++ids[id];
    }

    std::array<std::pair<int, int>, 3> max_vals{};
    max_vals.fill({ 0, 0 });

    for (auto& p : ids)
    {
        std::int32_t pos{ 0 };
        while (pos < 3)
        {
            if (p.second < max_vals[pos].second)
                break;
            ++pos;
        }

        std::pair<int, int> swap_val{ p };
        while (pos > 0)
        {
            --pos;
            std::swap(swap_val, max_vals[pos]);
        }
    }

    for (auto& val : max_vals)
    {
        result *= val.first;
    }

    return result;
}

std::uint64_t part_two(data_type& data)
{
    std::uint64_t result{ 1 };

    std::unordered_map<int, int> ids{};
    for (auto& id : data)
    {
        ids.find(id) == ids.end() ? ids[id] = 1 : ++ids[id];
    }

    std::array<std::pair<int, int>, 3> max_vals{ };
    max_vals.fill({ 0, std::numeric_limits<std::int32_t>::max() });

    for (auto& p : ids)
    {
        std::int32_t pos{ 0 };
        while(pos < 3)
        {
            if (p.second > max_vals[pos].second)
                break;
            ++pos;
        }

        std::pair<int, int> swap_val{ p };
        while (pos > 0)
        {
            --pos;
            std::swap(swap_val, max_vals[pos]);
        }
    }

    for (auto& val : max_vals)
    {
        result *= val.first;
    }

    return result;
}