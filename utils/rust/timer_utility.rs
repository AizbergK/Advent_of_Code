use std::time::{Duration, Instant};

pub struct TimerUtility {
    start: Instant,
}

impl TimerUtility {
    pub fn new() -> Self {
        Self {
            start: Instant::now(),
        }
    }

    pub fn start_timer(&mut self) {
        self.start = Instant::now();
    }

    pub fn get_duration(&self, comment: &str) {
        let message = format_duration(self.start.elapsed());
        if comment.is_empty() {
            println!("{message}");
        } else {
            println!("{message:<10}: {comment}");
        }
    }
}

fn format_duration(duration: Duration) -> String {
    let ns = duration.as_nanos();
    match ns {
        0..1_000 => format!("{ns}ns"),
        1_000..1_000_000 => format!("{:.3}\u{00B5}s", ns as f64 / 1_000.0),
        1_000_000..1_000_000_000 => format!("{:.3}ms", ns as f64 / 1_000_000.0),
        _ => format!("{:.3}s", duration.as_secs_f64()),
    }
}
