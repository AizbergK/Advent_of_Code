#include "include_everything.h"

using data_type = std::vector<std::string>;

void run_program(std::string const& input, std::string_view comment);
void read_data(std::string const& input_path, data_type& data);
std::uint64_t part_one(data_type& data);
std::uint64_t part_two(data_type& data);

int main()
{
    // 249.300µs : input day03
    // 144.400µs : part1
    // 6.125ms   : part2
    run_program(TEST_PATH, "test input");
    run_program(INPUT_PATH, "input day03");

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

    std::string line{};
    while (std::getline(input, line))
    {
        data.emplace_back(line);
    }
}

std::uint64_t part_one(data_type& data)
{
    std::uint64_t result{};

    std::size_t const w{ data[0].size() };
    std::size_t const h{ data.size() };

    for (std::size_t i{ 0 }; i < h - 1; ++i)
    {
        for (std::size_t j{ 0 }; j < w - 1; ++j)
        {
            if (data[i][j] == '#')
            {
                for (std::size_t sq{ j + 1 }; sq < w; ++sq)
                {
                    if (data[i][sq] == '#')
                    {
                        auto const side{ sq - j };
                        if (i + side < h && 
                            data[i + side][j]  == '#' &&
                            data[i + side][sq] == '#')
                        {
                            ++result;
                        }
                    }
                }
            }
        }
    }

    return result;
}

std::uint64_t part_two(data_type& data)
{
    std::uint64_t result{};

    std::int32_t const w{ static_cast<std::int32_t>(data[0].size()) };
    std::int32_t const h{ static_cast<std::int32_t>(data.size()) };

    result += part_one(data);
    for (std::int32_t i{ 0 }; i < h - 1; ++i)
    {
        for (std::int32_t j{ 0 }; j < w - 1; ++j)
        {
            if (data[i][j] == '#')
            {
                for (std::int32_t sq_i{ i + 1 }; sq_i < h; ++sq_i)
                {
                    for (std::int32_t sq_j{ j + 1 }; sq_j < w; ++sq_j)
                    {
                        if (data[sq_i][sq_j] == '#')
                        {
                            auto const i_rise{ sq_i - i };
                            auto const j_rise{ sq_j - j };
                            auto const cor_1_i{ i + j_rise };
                            auto const cor_1_j{ j - i_rise };
                            auto const cor_2_i{ sq_i + j_rise };
                            auto const cor_2_j{ sq_j - i_rise };

                            if (cor_1_i >= 0 && cor_1_i < h &&
                                cor_1_j >= 0 && cor_1_j < w &&
                                cor_2_i >= 0 && cor_2_i < h &&
                                cor_2_j >= 0 && cor_2_j < w &&
                                data[cor_1_i][cor_1_j] == '#' &&
                                data[cor_2_i][cor_2_j] == '#'
                                )
                            {
                                ++result;
                            }
                        }
                    }
                }
            }
        }
    }

    return result;

    return result;
}