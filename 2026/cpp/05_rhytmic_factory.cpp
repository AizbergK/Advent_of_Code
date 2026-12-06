#include "include_everything.h"

enum class op_code
{
    no_op, from_to, div, mul, oct, bksp, but
};

struct Operation
{
    op_code op_id{ op_code::no_op };
    std::int32_t A{ 0 };
    std::int32_t B{ 0 };

    std::int32_t const apply_op(std::int32_t number)
    {
        switch (op_id)
        {
        case op_code::from_to:
        {
            std::string num{ std::to_string(number) };
            std::ranges::replace(num, '0' + A, '0' + B);
            return std::stoi(num);
        }
        case op_code::div:
            return number / A;
        case op_code::mul:
            return number * A;
        case op_code::oct:
            return std::stoi(std::format("{:o}", number)); ;
        case op_code::bksp:
            return number / 10;
        case op_code::but:
            return number * 10 + A;
        default:
            break;
        }
    }
};

using data_type = std::vector<Operation>;

void run_program(std::string const& input, std::string_view comment);
void read_data(std::string const& input_path, data_type& data);
std::uint64_t part_one(data_type& data);
std::uint64_t part_two(data_type& data);

int main()
{
    // 145.500µs : input day05
    // 32.100µs  : part1
    // 3.325ms   : part2
    run_program(TEST_PATH, "test input");
    run_program(INPUT_PATH, "input day05");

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

    char ch{};
    std::int32_t pos{ 0 };
    while(input >> ch)
    {
        if (ch == '[')
        {
            Operation op{};
            input >> ch;
            switch (ch)
            {
            case '*': 
                input >> op.A;
                op.op_id = op_code::mul;
                break;
            case '/': 
                input >> op.A;
                op.op_id = op_code::div;
                break;
            case 'o': 
                op.op_id = op_code::oct; 
                input.ignore(2);
                break;
            case 'b': 
                op.op_id = op_code::bksp;
                input.ignore(3);
                break;
            default:
                input.putback(ch);
                input >> op.A;
                if (input.peek() == '-')
                {
                    input.ignore(2);
                    input >> op.B;
                    op.op_id = op_code::from_to;
                }
                else
                {
                    op.op_id = op_code::but;
                }
            }
            input >> ch;
            if (ch == ']')
            {
                data.emplace_back(op);
            }
            else
            {
                throw;
            }
        }
    }
}

std::uint64_t part_one(data_type& data)
{
    std::uint64_t result{};

    std::int32_t visited{ 0 };
    std::vector<std::int32_t> numbers{ 0 };
    std::unordered_set<std::int32_t> seen_numbers{ 0 };

    for (std::int32_t i{ 0 }; i < 3; ++i)
    {
        std::unordered_set<std::int32_t> new_numbers{};
        for (std::int32_t j{ visited }; j < numbers.size(); ++j)
        {
            for (auto & op : data)
            {
                auto const pos_num{ op.apply_op(numbers[j]) };
                if (seen_numbers.find(pos_num) == seen_numbers.end())
                {
                    new_numbers.emplace(pos_num);
                }
            }
        }
        visited = numbers.size();
        seen_numbers.insert(new_numbers.begin(), new_numbers.end());
        numbers.insert(numbers.end(), new_numbers.begin(), new_numbers.end());
    }

    result = std::accumulate(numbers.begin(), numbers.end(), 0);

    return result;
}

std::uint64_t part_two(data_type& data)
{
    std::uint64_t result{};

    std::int32_t visited{ 0 };
    std::vector<std::int32_t> numbers{ 0 };
    std::unordered_set<std::int32_t> seen_numbers{ 0 };

    while (visited < numbers.size())
    {
        std::unordered_set<std::int32_t> new_numbers{};
        for (std::int32_t j{ visited }; j < numbers.size(); ++j)
        {
            for (auto& op : data)
            {
                auto const pos_num{ op.apply_op(numbers[j]) };
                if (pos_num < 10'000 && seen_numbers.find(pos_num) == seen_numbers.end())
                {
                    new_numbers.emplace(pos_num);
                }
            }
        }
        visited = numbers.size();
        seen_numbers.insert(new_numbers.begin(), new_numbers.end());
        numbers.insert(numbers.end(), new_numbers.begin(), new_numbers.end());
    }

    result = std::accumulate(numbers.begin(), numbers.end(), 0);

    return result;
}