#[derive(Debug)]
struct IsPrime{
    primes: Vec<u64>,
}

impl IsPrime {
    
    fn new() -> Self {
        IsPrime {primes: vec![2]}
    }

    fn next_prime(&mut self) {

        let mut broken = false;
        let mut n = self.primes.last().unwrap().clone();

        n += 1;

        'search: loop {
            'devide: for p in &self.primes {
                if n % *p == 0 {
                    n += 1;
                    broken = true;
                    break 'devide;
                } else if n < (*p)*(*p) {
                    break 'search;
                }
            }
            if broken {
                broken = false;
            } else {
                break 'search;
            }
        }
        self.primes.push(n);
    }

    fn add_primes(&mut self, n: u64) {
        while n > self.primes.last().unwrap().clone() * self.primes.last().unwrap().clone() {
            self.next_prime();
        }
    }

    fn is_prime(&mut self, n: u64) -> bool {
        if n <= 1 {
            return false;
        }
        if n <= *self.primes.last().unwrap() {
            let found = self.primes.iter().find(|&&x| x == n);
            match found {
                Some(_p) => {
                    return true;
                }
                None => {
                    return false;
                }
            }
        }
        self.add_primes(n);
        for p in &self.primes {
            if n % *p == 0 {
                return false;
            } else if n < p * p {
                return true;
            }
        }
        return true;
    }
}

fn main(){
    let mut inst = IsPrime::new();
    let mut is_prime = |n: u64| {
        inst.is_prime(n)
    };

    for i in 0..123456789u64 {
        if is_prime(i) {
            print!("{i}, ");
        }
    }

    println!();
}
