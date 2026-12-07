#include "include_everything.h"

struct Pt {
    std::int32_t x;
    std::int32_t y;

    void rotate_90(std::int32_t middle)
    {
        auto const old_x = x;
        x = 2 * middle - y;
        y = old_x;
    }
    void flip_x(std::int32_t middle)
    {
        y = 2 * middle - y;
    }
    void flip_y(std::int32_t middle)
    {
        x = 2 * middle - x;
    }
    bool operator==(Pt const& other) const = default;
};

using data_type = std::unordered_map<std::int32_t, std::unordered_set<std::int32_t>>;

void run_program(std::string const& input, std::string_view comment, std::array<Pt, 3>&, std::int32_t target);
void read_data(std::string const& input_path, data_type& data);
std::uint64_t part_one(data_type& data);
std::string part_two(data_type& data, std::array<Pt, 3>&, std::int32_t target);

int main()
{
    // 2.824ms   : input day06
    // 6.060ms   : part1
    // 5.970ms   : part2
    std::array<Pt, 3> tar_pt_test{ { { 11, 20 },{ 10, 22 },{ 12, 20 } } };
    std::array<Pt, 3> tar_pt_data{ { { 47, 30 },{ 29, 59 },{ 56, 35 } } };
    run_program(TEST_PATH, "test input", tar_pt_test, 7);
    run_program(INPUT_PATH, "input day06", tar_pt_data, 2026);

    return 0;
}

void run_program(std::string const& input, std::string_view comment, std::array<Pt, 3>& tar_pt, std::int32_t target)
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
    auto const part_two_result = part_two(data, tar_pt, target);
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

    std::int32_t corner_count{ 0 }, side_count{ 0 }, middle_count{ 0 };
    for (auto& [id, nodes] : data)
    {
        switch (nodes.size())
        {
        case 2: ++corner_count; break;
        case 3: ++side_count; break;
        case 4: ++middle_count; break;
        default: throw;
        }
    }

    if (data.size() != middle_count + side_count + corner_count) throw;
}

std::vector<std::int32_t> get_grid(data_type& data)
{
    auto all_nodes{ data };

    std::int32_t const side{ static_cast<std::int32_t>(std::sqrt(data.size())) };
    std::vector<std::int32_t> grid(side * side, 0);
        std::int32_t first_corner{};

    for (auto& [id, nodes] : data)
    {
        if (nodes.size() == 2)
        {
            first_corner = id;
            break;
        }
    }

    for (std::int32_t i{ 0 }; i < side; ++i)
    {
        for (std::int32_t j{ 0 }; j < side; ++j)
        {
            if (j == 0 && i == 0)
            {
                grid[i * side + j] = first_corner;
            }
            else for (auto& [id, nodes] : all_nodes)
            {
                if (j == 0)
                {
                    auto const top_id{ grid[(i - 1) * side + j] };
                    if (nodes.size() < 4 && nodes.find(top_id) != nodes.end())
                    {
                        grid[i * side + j] = id;
                        all_nodes[top_id].erase(id);
                        all_nodes[id].erase(top_id);
                        break;
                    }
                }
                else if (i == 0)
                {
                    auto const left_id{ grid[i * side + j - 1] };
                    if (nodes.size() < 4 && nodes.find(left_id) != nodes.end())
                    {
                        grid[i * side + j] = id;
                        all_nodes[left_id].erase(id);
                        nodes.erase(left_id);
                        break;
                    }
                }
                else
                {
                    auto const left_id{ grid[i * side + j - 1] };
                    auto const top_id{ grid[(i - 1) * side + j] };
                    if (nodes.find(left_id) != nodes.end() &&
                        nodes.find(top_id) != nodes.end())
                    {
                        grid[i * side + j] = id;
                        all_nodes[left_id].erase(id);
                        nodes.erase(left_id);
                        all_nodes[top_id].erase(id);
                        nodes.erase(top_id);
                        break;
                    }
                }
            }
        }
    }

    return std::move(grid);
}

std::uint64_t part_one(data_type& data)
{
    std::int32_t const side{ static_cast<std::int32_t>(std::sqrt(data.size())) };
    auto const grid{ get_grid(data) };

    return grid[grid.size() / 2];
}

std::string part_two(data_type& data, std::array<Pt, 3>& tar_pt, std::int32_t target)
{
    std::string result{ "not found" };

    std::int32_t const side{ static_cast<std::int32_t>(std::sqrt(data.size())) };
    std::int32_t const middle{ side / 2 };
    auto const grid{ get_grid(data) };

    std::array<Pt, 4> points{  };
    
    for (std::int32_t i{ 0 }; i < side; ++i)
    {
        for (std::int32_t j{ 0 }; j < side; ++j)
        {
            switch (grid[i * side + j])
            {
            case 1:    points[0] = { i, j }; break;
            case 2:    points[1] = { i, j }; break;
            case 3:    points[2] = { i, j }; break;
            default: break;
            }
            if (grid[i * side + j] == target)
            {
                points[3] = { i, j };
            }
        }
    }

    auto rot_trans = [&](){
        for (std::int32_t i{ 0 }; i < 4; ++i)
        {
            for (auto& point : points)
            {
                point.rotate_90(middle);
            }
            Pt const pt_1_trans{ tar_pt[0].x - points[0].x, tar_pt[0].y - points[0].y};
            for (auto& point : points)
            {
                point.x += pt_1_trans.x; point.y += pt_1_trans.y;
            }
            if (points[1] == tar_pt[1] && points[2] == tar_pt[2])
            {
                result = std::to_string(points[3].x) + "," + std::to_string(points[3].y);
            }
            for (auto& point : points)
            {
                point.x -= pt_1_trans.x; point.y -= pt_1_trans.y;
            }
        }
    };

    rot_trans();
    for (auto& point : points)
    {
        point.flip_x(middle);
    }
    rot_trans();

    return result;
}