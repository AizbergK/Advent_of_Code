#[path = "../../utils/rust/timer_utility.rs"]
mod timer_utility;

use timer_utility::TimerUtility;
use std::fs;
use std::collections::HashMap;

fn main() {
    run_program("utils/test.txt", "test input");
    run_program("utils/input.txt", "input day01");
}

fn run_program(path: &str, comment: &str) {
    let mut timer = TimerUtility::new();
    let input_data = read_data(path);
    timer.get_duration(comment);

    timer.start_timer();
    let part_one_result = part1(&input_data);
    timer.get_duration("part1");

    timer.start_timer();
    let part_two_result = part2(&input_data);
    timer.get_duration("part2");

    println!("{part_one_result}\n{part_two_result}\n");
}

fn read_data(path: &str) -> Vec<i32> {
    fs::read_to_string(path)
        .expect("could not read input file")
        .split_whitespace()
        .map(str::parse::<i32>)
        .collect::<Result<Vec<i32>, _>>()
        .expect("expected an integer in the input")
}

fn part1(data : &Vec<i32>) -> i64 {
    let mut result : i64 = 1;
    
    let mut appearences : HashMap<i32, i32> = HashMap::new();

    for id in data {
        let id_entry = appearences.entry(*id).or_insert(0);
        *id_entry += 1;
    }

    for _ in 0..3 {
        let (&id, _) = appearences
            .iter()
            .max_by_key(|(_, count)| **count)
            .expect("expected at least one ID");

        result *= i64::from(id);
        appearences.remove(&id);
    }

    return result;
}

fn part2(data : &Vec<i32>) -> i64 {
    let mut result : i64 = 1;
    
    let mut appearences : HashMap<i32, i32> = HashMap::new();

    for id in data {
        let id_entry = appearences.entry(*id).or_insert(0);
        *id_entry += 1;
    }

    for _ in 0..3 {
        let (&id, _) = appearences
            .iter()
            .min_by_key(|(_, count)| **count)
            .expect("expected at least one ID");

        result *= i64::from(id);
        appearences.remove(&id);
    }

    return result;
}
