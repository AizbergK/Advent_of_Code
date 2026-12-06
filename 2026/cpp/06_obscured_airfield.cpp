#include "include_everything.h"

using data_type = std::unordered_map<std::int32_t, std::unordered_set<std::int32_t>>;

void run_program(std::string const& input, std::string_view comment);
void read_data(std::string const& input_path, data_type& data);
std::uint64_t part_one(data_type& data);
std::uint64_t part_two(data_type& data);

int main()
{
    // 00.000µs : input day06
    // 00.000µs : part1
    // 00.000µs : part2
    run_program(TEST_PATH, "test input");
    run_program(INPUT_PATH, "input day06");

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
        std::stringstream iss{ line };
        std::int32_t node1{}, node2{};
        iss >> node1;
        iss.ignore(1);
        while (iss >> node2)
        {
            data[node1].emplace(node2);
            data[node2].emplace(node1);
            iss.ignore(1);
        }
    }
}

std::uint64_t part_one(data_type& data)
{
    std::uint64_t result{};

    std::vector<std::pair<std::int32_t, std::unordered_set<std::int32_t>>> corners{};
    std::vector<std::set<std::int32_t>> corners_bfs{};

    for (auto& key_val : data)
    {
        if (key_val.second.size() == 2)
        {
            corners.emplace_back(key_val);
        }
    }

    for (auto const &corner : corners)
    {
        std::set<std::int32_t> ordered{};
        std::unordered_map<std::int32_t, std::int32_t> visited{};
        std::queue<std::pair<std::int32_t, std::int32_t>> to_visit{};
        to_visit.push({ corner.first, 0 });
        visited[corner.first] = 0;

        while (!to_visit.empty())
        {
            auto const [node, distance]{ to_visit.front() };
            to_visit.pop();
            for (auto const to : data[node])
            {
                if (visited.find(to) == visited.end())
                {
                    visited[to] = distance + 1;
                    to_visit.push({ to, distance + 1 });
                    ordered.emplace(to * 1000 + distance + 1);
                }
            }
        }
        corners_bfs.emplace_back(std::move(ordered));
    }

    std::set<std::int32_t> result_set1{}, result_set2{}, result_set{};
    std::set_intersection(
        corners_bfs[0].begin(), corners_bfs[0].end(),
        corners_bfs[1].begin(), corners_bfs[1].end(),
        std::inserter(result_set1, result_set1.end()));
    std::set_intersection(
        corners_bfs[2].begin(), corners_bfs[2].end(),
        corners_bfs[3].begin(), corners_bfs[3].end(),
        std::inserter(result_set2, result_set2.end()));
    std::set_intersection(
        result_set1.begin(), result_set1.end(),
        result_set2.begin(), result_set2.end(),
        std::inserter(result_set, result_set.end()));

    result =(*result_set.begin()) / 1000;

    return result;
}

std::uint64_t part_two(data_type& data)
{
    std::uint64_t result{};



    return result;
}