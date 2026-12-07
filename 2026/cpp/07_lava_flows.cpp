#include "include_everything.h"

struct point {
    std::int32_t x{ 0 };
    std::int32_t y{ 0 };
    bool solved{ false };
    std::string name{};

    point operator +(point const& other) const
    {
        return point{ this->x + other.x, this->y + other.y, this->solved || other.solved };
    }
    point operator -(point const& other) const
    {
        return point{ this->x - other.x, this->y - other.y, this->solved || other.solved };
    }
    point operator +=(point const& other) const
    {
        return (*this) + other;
    }
    point operator /(std::int32_t const div) const
    {
        return point{ this->x / div, this->y / div, this->solved };
    }
};

struct from {
    point &pt;
    point distance{};
};

struct between {
    point& pt1, & pt2;
};

struct points {
    std::unordered_map<std::string, point> _points;
    std::unordered_map<std::string, from> _from;
    std::unordered_map<std::string, between> _between;
    std::unordered_set<std::string> _unsolved;
};

using data_type = points;

void run_program(std::string const& input, std::string_view comment, bool);
void read_data(std::string const& input_path, data_type& data);
std::string part_one(data_type& data);
std::string part_two(data_type& data);

int main()
{
    // 00.000µs : input day07
    // 00.000µs : part1
    // 00.000µs : part2
    run_program(TEST_PATH, "test input", false);
    run_program(INPUT_PATH, "input day07", true);

    return 0;
}

void run_program(std::string const& input, std::string_view comment, bool for_real)
{
    data_type data{};

    TimerUtility timer;

    // Read and parse input
    timer.startTimer();
    read_data(input, data);
    timer.getDuration(comment);

    std::string part_two_result{};

    // Part one
    timer.startTimer();
    auto const part_one_result = part_one(data);
    timer.getDuration("part1");

    // Part two
    if (for_real)
    {
        timer.startTimer();
        part_two_result = part_two(data);
        timer.getDuration("part2");
    }

    std::println("{0}", part_one_result);
    if (for_real)
    {
        std::println("{0}", part_two_result);
    }

    std::cout << std::endl;
}



void solve_points(data_type& data)
{
    bool unfinished{ true };
    while(!data._unsolved.empty() && unfinished)
    {
        unfinished = false;
        std::unordered_set<std::string> to_erase{};
        for (auto const& pt : data._unsolved)
        {
            //here i need to check of the constraint is solved the other way
            if (data._from.contains(pt) && data._from.at(pt).pt.solved)
            {
                data._points.at(pt) = data._from.at(pt).distance + data._from.at(pt).pt;
                to_erase.emplace(pt);
            }
        }
        for (auto const& pt : data._between)
        {
            auto const solved1{ data._points.at(pt.first).solved };
            auto const solved2{ pt.second.pt1.solved };
            auto const solved3{ pt.second.pt2.solved };

            if (solved1 && solved2 && solved3) 
            {
                continue;
            }
            if (solved1 && solved2)
            {
                auto const dx{ data._points.at(pt.first) - pt.second.pt1 };
                pt.second.pt2 = data._points.at(pt.first) + dx;
                to_erase.emplace(pt.second.pt2.name);
            }
            if (solved1 && solved3)
            {
                auto const dx{ data._points.at(pt.first) - pt.second.pt2 };
                pt.second.pt1 = data._points.at(pt.first) + dx;
                to_erase.emplace(pt.second.pt1.name);
            }
            if (solved2 && solved3)
            {
                data._points.at(pt.first) = (pt.second.pt1 + pt.second.pt2) / 2;
                to_erase.emplace(pt.first);
            }
        }
        for (auto const& id : to_erase)
        {
            data._unsolved.erase(id);
            unfinished = true;
        }
    }
}

void read_data(std::string const& input_path, data_type& data)
{
    std::ifstream input(input_path);

    std::string line{};
    while (std::getline(input, line))
    {
        std::stringstream iss{ line };
        std::string name{};
        iss >> name;
        data._points[name];
        iss.ignore(4);
        if (iss.peek() == 'a')
        {
            point pt{ 0, 0, true, name };
            iss.ignore(3);
            iss >> pt.x;
            iss.ignore(1);
            iss >> pt.y;
            data._points.insert_or_assign(name, point{ pt });
        }
        else if (iss.peek() == 'b')
        {
            std::string A{}, B{};
            iss.ignore(8);
            iss >> A;
            iss.ignore(5);
            iss >> B;
            data._between.emplace(name, between{ data._points[A], data._points[B] });
            data._points[A].name = A;
            data._points[B].name = B;
        }
        else
        {
            point pt{};
            iss >> pt.x;
            iss.ignore(1);
            iss >> pt.y;
            iss.ignore(6);
            iss >> pt.name;
            data._from.emplace(name, from{ data._points[pt.name], pt });
        }
    }
    for (auto const& pt : data._points)
    {
        if (!pt.second.solved)
        {
            data._unsolved.emplace(pt.first);
        }
    }

    solve_points(data);
}

std::string part_one(data_type& data)
{
    return std::string{ std::to_string(data._points["SHOVEL"].x) + "," + std::to_string(data._points["SHOVEL"].y)};
}

std::string part_two(data_type& data)
{
    return std::string{ std::to_string(data._points["X"].x) + "," + std::to_string(data._points["X"].y) };
}