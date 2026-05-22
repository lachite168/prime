class Is_Prime:

    def __init__(self):
        self.primes = [2]

    def next_prime(self):
        n = self.primes[-1] + 1
        while True:
            for p in self.primes:
                if n % p == 0:
                    n += 1
                    break
                elif n < p**2:
                    self.primes.append(n)
                    return
            else:
                self.primes.append(n)
                return

    def add_primes(self, n):
        while n > self.primes[-1]**2:
            self.next_prime()

    def is_prime(self, n):
        if n <= 1:
            return False
        if n <= self.primes[-1]:
            if n in self.primes:
                return True
            else:
                return False
        self.add_primes(n)
        for p in self.primes:
            if n % p == 0:
                return False
            elif n < p**2:
                return True
        return True

inst = Is_Prime()
is_prime = inst.is_prime


def main():

    for i in range(1, 123456789):
        if is_prime(i):
            print(i, end=", ")


if __name__ == "__main__":
    main()
